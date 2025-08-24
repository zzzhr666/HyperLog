#include "effective_sinks.h"


logger::EffectiveSink::EffectiveSink(Config config)
        : config_(std::move(config)),
          formatter_(std::make_unique<EffectiveFormatter>()),
          task_runner_(NEW_TASK_RUNNER(10086)),
          compression_(std::make_unique<compress::ZstdCompress>()) {
    LOG_INFO(
            "EffectiveSink Created! directory path:{}, file prefix:{}, client_public_key:{}, interval duration:{}, single file max size:{},total file max size:{}.",
            config_.directory_path.string(), config_.file_prefix, logger::crypto::BinaryKeyToHex(config_.public_key), config_.interval_duration,
            config_.single_file_max_size.count(), config_.total_file_max_size.count());

    // 1. 初始化日志目录，如果不存在则创建
    if (!std::filesystem::exists(config_.directory_path)) {
        std::filesystem::create_directories(config_.directory_path);
    }

    main_mmap_cache_ = std::make_unique<MmapAux>(config_.directory_path / "main_cache");
    slave_mmap_cache_ = std::make_unique<MmapAux>(config_.directory_path / "slave cache");

    // 2. 初始化加密模块：生成客户端 ECDH 密钥对，并与服务端公钥协商共享密钥
    auto [client_private_key, client_public_key] = crypto::GenerateEcdhKey();
    client_public_key_ = std::move(client_public_key);
    std::string server_public_key = config_.public_key;
    std::string shared_secret = crypto::GenerateEcdhSharedSecret(client_private_key, server_public_key);
    crypto_ = std::make_unique<crypto::AesCrypto>(shared_secret);

    // 3. 检查 mmap 缓存是否成功创建
    if (main_mmap_cache_ == nullptr || slave_mmap_cache_ == nullptr) {
        LOG_ERROR("Initialization in EffectiveSink failed: mmap failed.");
        throw std::runtime_error("EffectiveSink::EffectiveSink: create mmap failed.");
    }

    // 4. 如果从缓存不为空，说明之前可能有未写入文件的数据：
    //    标记从缓存可用，执行落盘操作，并等待任务执行完成
    if (!slave_mmap_cache_->Empty()) {
        Prepare2File_(); // 将缓存写入文件
        WAIT_TASK_IDLE(task_runner_); // 等待后台任务完成，确保数据落盘
        is_slave_free_.store(true, std::memory_order_release);
    }

    // 5. 如果主缓存不为空：
    //    先检查从缓存是否空闲，如果空闲则交换缓存（主→从），再落盘
    if (!main_mmap_cache_->Empty()) {
        if (is_slave_free_.load(std::memory_order_acquire)) {
            is_slave_free_.store(false, std::memory_order_release);
            SwapCache_(); // 主从缓存交换
        }
        Prepare2File_(); // 写入文件
    }

    // 6. 提交定时任务：周期性执行文件清理（删除超出限制的旧日志文件）
    POST_REPEATED_TASK(task_runner_, [this] {
        EliminateFiles_();
    }, config_.interval_duration, -1);
}


void logger::EffectiveSink::SetFormatter(std::unique_ptr<Formatter> formatter) {
    formatter_ = std::move(formatter);
}

void logger::EffectiveSink::Log(LogMessage const& msg) {
    // 每个线程独立的日志格式化缓冲区，避免线程竞争
    thread_local MemoryBuffer buffer;
    // 将日志消息格式化后写入 buffer
    formatter_->Format(msg, &buffer);
    LOG_INFO("BEFORE COMPRESS:{}",crypto::BinaryKeyToHex(buffer));
    LOG_INFO("buffer.size:{}",buffer.size());

    // 如果主缓存区为空，则重置压缩流状态
    if (main_mmap_cache_->Empty()) {
        compression_->ResetStream();
        LOG_INFO("Main cache empty, reset compression stream");
    }


    {
        // 加锁，保证压缩/加密/写入缓存的线程安全
        std::lock_guard<std::mutex> lock(mutex_);


        // 预估压缩后的最大大小，并为压缩缓冲区预留空间
        size_t max_compressed_size = compression_->CompressBound(buffer.size());
        compress_buffer_.resize(max_compressed_size);
        LOG_INFO("before compress: {}",crypto::BinaryKeyToHex(buffer));
        // 执行压缩，将格式化后的日志写入 compress_buffer_
        size_t after_compressed_size = compression_->Compress(
                buffer.data(), buffer.size(),
                compress_buffer_.data(), max_compressed_size
        );
        LOG_INFO("after compress: {}",crypto::BinaryKeyToHex(std::string(compress_buffer_.data(),after_compressed_size)));

        // 压缩失败时记录错误并返回
        if (after_compressed_size == 0) {
            LOG_ERROR("EffectiveSink::Log: compress failed.");
            return;
        }


        // 清空加密缓冲区，并为压缩数据 + 可能的填充空间预留
        encryption_buffer_.clear();
        encryption_buffer_.reserve(after_compressed_size + 16);

        // 执行加密，将压缩数据写入 encryption_buffer_
        crypto_->Encrypt(compress_buffer_.data(), after_compressed_size, encryption_buffer_);


        // 加密失败时记录错误
        if (encryption_buffer_.empty()) {
            LOG_ERROR("EffectiveSink::Encrypt failed!");
            return;
        }

        // 将加密后的数据写入缓存区（主缓存或从缓存）
        Write2Cache_(encryption_buffer_.data(), encryption_buffer_.size(),after_compressed_size);
        LOG_INFO("compress size: {}",after_compressed_size);

    }
    // 判断是否需要触发缓存写文件
    if (Cache2FileNecessary_()) {
        // 如果从缓存空闲，则切换主从缓存（双缓冲写文件机制）
        if (is_slave_free_.load(std::memory_order_acquire)) {
            is_slave_free_.store(false, std::memory_order_release);
            SwapCache_();
        }

        // 将缓存准备写入文件
        Prepare2File_();
    }


}


void logger::EffectiveSink::Flush() {
    Prepare2File_();
    WAIT_TASK_IDLE(task_runner_);

    if (is_slave_free_.load(std::memory_order_acquire)) {
        is_slave_free_.store(false, std::memory_order_release);
        SwapCache_();
    }
    Prepare2File_();
    WAIT_TASK_IDLE(task_runner_);
}


// 将当前缓存内容异步写入文件
void logger::EffectiveSink::Prepare2File_() {
    // 将 Cache2File_ 的任务提交到 task_runner_ 异步执行
    POST_TASK(task_runner_, [this] {
        Cache2File_();
    });
}

// 实际执行缓存写入文件操作
void logger::EffectiveSink::Cache2File_() {
    // 如果 slave cache 处于空闲状态，则直接返回
    if (is_slave_free_.load(std::memory_order_acquire)) {
        return;
    }

    // 如果 slave cache 没有数据，则标记为空闲并返回
    if (slave_mmap_cache_->Empty()) {
        is_slave_free_.store(true, std::memory_order_release);
        return;
    }

    {
        // 获取当前可写文件路径
        auto file_path = GetFilePath_();

        // 构建文件块头
        detail::ChunkHeader chunk_header;
        chunk_header.chunk_size = slave_mmap_cache_->Size(); // 缓存数据大小

        // 拷贝客户端公钥到文件块头
        std::ranges::copy(client_public_key_,chunk_header.client_public_key.begin());

        // 打开文件，二进制追加模式
        std::ofstream ofs(file_path, std::ios::binary | std::ios::app);
        if (!ofs) {
            LOG_ERROR("Cache2File_ failed to open file: {}", file_path.string());
        } else {
            // 先写入块头
            ofs.write(reinterpret_cast<const char*>(&chunk_header), sizeof(chunk_header));
            // 再写入缓存数据
            ofs.write(reinterpret_cast<const char*>(slave_mmap_cache_->Data()),
                      static_cast<long>(chunk_header.chunk_size));
            LOG_INFO("Cache2File_ successfully wrote {} bytes to file.", chunk_header.chunk_size);
        }
    }

    // 写入完成后清空 slave cache
    slave_mmap_cache_->Clear();


    // 标记 slave cache 为可用
    is_slave_free_.store(true, std::memory_order_release);
}


// 获取当前日志文件路径，根据单文件大小和时间戳自动生成
std::filesystem::path logger::EffectiveSink::GetFilePath_() {
    // lambda：生成按时间戳命名的文件前缀路径
    auto GetDateTime = [this]() -> std::filesystem::path {
        // 使用 fmt 格式化 system_clock::now() 时间
        auto time_string = fmt::format("{:%Y%m%d%H%M%S}", std::chrono::system_clock::now());
        return config_.directory_path / (config_.file_prefix + '_' + std::move(time_string));
    };

    // 如果 log_file_path_ 为空，第一次写入，直接生成新文件
    if (log_file_path_.empty()) {
        log_file_path_ = GetDateTime().string() + ".log";
    } else {
        // 检查当前文件大小
        size_t file_size = fs::GetFileSize(log_file_path_);
        auto single_file_max_bytes = space_cast<Bytes>(config_.single_file_max_size);

        // 如果当前文件超过单文件最大值，则生成新文件
        if (file_size >= single_file_max_bytes.count()) {
            std::filesystem::path date_time_path = GetDateTime();
            std::string file_path = date_time_path.string() + ".log";

            if (std::filesystem::exists(file_path)) {
                // 如果同一时间戳文件已经存在，找到最大索引，生成新文件名
                unsigned int index = 0;
                for (const auto& p: std::filesystem::directory_iterator(config_.directory_path)) {
                    if (p.path().string().find(date_time_path.string()) != std::string::npos) {
                        ++index;
                    }
                }
                // 添加索引避免覆盖
                log_file_path_ = date_time_path.string() + '_' + std::to_string(index) + ".log";
            } else {
                log_file_path_ = file_path;
            }
        }
    }

    // 打印当前写入文件路径
    LOG_INFO("EffectiveSink::GetFilePath: {}", log_file_path_.string());
    return log_file_path_;
}

bool logger::EffectiveSink::Cache2FileNecessary_() const {
    return main_mmap_cache_->GetRatio() > 0.8;
}

void logger::EffectiveSink::EliminateFiles_() const {
    // 日志输出，表示开始执行文件清理操作
    LOG_INFO("EffectiveSink::EliminateFiles start.");

    // 收集目录下所有 .log 文件到 vector 中
    std::vector<std::filesystem::path> files;
    for (auto& p: std::filesystem::directory_iterator(config_.directory_path)) {
        if (p.path().extension() == ".log") {
            // 只保留 .log 文件
            files.emplace_back(p.path()); // 添加到文件列表
        }
    }

    // 将文件按最后写入时间降序排序（最新的文件排在前面）
    std::ranges::sort(files, [](const std::filesystem::path& a, const std::filesystem::path& b) {
        return std::filesystem::last_write_time(a) > std::filesystem::last_write_time(b);
    });

    // 获取总文件大小限制（字节）
    const auto total_max_bytes = space_cast<Bytes>(config_.total_file_max_size).count();

    size_t size = 0; // 累积当前已经统计的文件大小
    bool threshold_reached = false; // 标记是否超过总文件大小限制

    // 遍历排序后的文件
    for (auto& file: files) {
        if (!threshold_reached) {
            // 累加文件大小
            size += fs::GetFileSize(file);

            // 如果超过阈值，设置标记为 true
            if (size > total_max_bytes) {
                threshold_reached = true;
            }
        }

        // 一旦超过阈值，删除剩余文件
        if (threshold_reached) {
            LOG_INFO("EffectiveSink:EliminateFiles_: remove file:{}", file.string()); // 输出删除日志
            std::filesystem::remove(file); // 删除文件
        }
    }
}

void logger::EffectiveSink::Write2Cache_(const void* data, size_t size,size_t compressed_size) const {
    detail::ItemHeader item_header;
    item_header.item_size = size;
    item_header.compressed_size = compressed_size;
    // 写入数据到主缓存
    main_mmap_cache_->Push(&item_header, sizeof(item_header));
    main_mmap_cache_->Push(data, size);
}

void logger::EffectiveSink::SwapCache_() {
    std::lock_guard<std::mutex> lock(mutex_);
    // 交换主缓存和备用缓存
    std::swap(main_mmap_cache_, slave_mmap_cache_);
}