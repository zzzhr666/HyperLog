#pragma once

#include <filesystem>
#include <array>
#include <vector>
#include <chrono>
#include <mutex>
#include <memory>
#include <fstream>
#include <atomic>
#include <fmt/chrono.h>
#include <fmt/ranges.h>

#include "sinks.h"
#include "space.h"
#include "compress/compress.h"
#include "compress/zstd_compress.h"
#include "context/context.h"
#include "crypto/crypto.h"
#include "crypto/aes_crypto.h"
#include "mmap/mmap_aux.h"
#include "formatter/effective_formatter.h"
#include "internal_log.h"
#include "utils/file_utils.h"


namespace logger::detail {
/**
 * @brief 文件块头结构体，用于标识日志文件块及存储公共信息
 */
struct ChunkHeader {
    /// 魔数，用于校验文件块是否有效
    static constexpr uint64_t kChunkMagic = 0x3144524145484B43; // CKHEADR1

    uint64_t magic; ///< 当前块的魔数，默认初始化为 kChunkMagic
    size_t chunk_size; ///< 块大小（字节）
    std::array<char,65> client_public_key{}; ///< 块关联的客户端公钥

    ChunkHeader()
        : magic(kChunkMagic), chunk_size(0) {
    }
};

/**
 * @brief 日志条目头结构体，用于标识单条日志及大小
 */
struct ItemHeader {
    /// 魔数，用于校验条目是否有效
    static constexpr uint64_t kItemMagic = 0x31444145484D5449; // ITMHEAD1

    uint64_t magic; ///< 条目魔数，默认初始化为 kItemMagic
    size_t item_size; ///< 条目大小（字节）
    size_t compressed_size;
    ItemHeader()
        : magic(kItemMagic), item_size(0) {
    }
};
} // namespace logger::detail

namespace logger {
/**
 * @brief 日志写入器，支持缓存、压缩、加密及周期性写入
 */
class EffectiveSink final : public LogSink {
public:
    /**
     * @brief 配置结构体，用于初始化日志写入器
     */
    struct Config {
        std::filesystem::path directory_path; ///< 日志存放目录
        std::string file_prefix; ///< 日志文件前缀
        std::string public_key; ///< 服务端公钥，用于加密
        std::chrono::minutes interval_duration; ///< 写入间隔（分钟）
        MegaBytes single_file_max_size; ///< 单个日志文件最大大小
        MegaBytes total_file_max_size; ///< 总日志文件最大占用大小

        Config()
            : interval_duration(5), single_file_max_size(4), total_file_max_size(100) {
        }
    };

    /**
     * @brief 构造函数
     * @param config 日志写入器配置
     */
    explicit EffectiveSink(Config config);

    /**
     * @brief 写入日志消息
     * @param msg 待写入的日志消息
     */
    void Log(LogMessage const& msg) override;

    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器对象
     */
    void SetFormatter(std::unique_ptr<Formatter> formatter) override;

    /**
     * @brief 强制将缓存写入文件
     */
    void Flush() override;

private:
    /**
     * @brief 交换主从缓存，保证写入操作不阻塞
     */
    void SwapCache_();

    /**
     * @brief 判断是否需要将缓存写入文件
     * @return true 需要写入，false 不需要
     */
    [[nodiscard]] bool Cache2FileNecessary_() const;

    /**
     * @brief 将数据写入缓存
     * @param data 数据指针
     * @param size 数据大小
     */
    void Write2Cache_(const void* data, size_t size,size_t compressed_size) const;


    /**
    * @brief 准备写入文件
    *
    * 负责创建目录、生成文件路径和初始化缓存，为写入操作做准备。
    */
    void Prepare2File_();

    /**
     * @brief 将缓存写入文件
     *
     * 负责压缩、加密缓存数据并写入磁盘，同时处理文件轮转和大小限制。
     */
    void Cache2File_();


    /**
     * @brief 获取当前日志文件路径
     * @return 日志文件完整路径
     */
    std::filesystem::path GetFilePath_();

    /**
     * @brief 删除超过限制的老日志文件
     */
    void EliminateFiles_() const;

private:
    Config config_; ///< 日志写入器配置
    std::mutex mutex_; ///< 互斥锁，保证线程安全
    std::unique_ptr<Formatter> formatter_; ///< 日志格式化器
    context::TaskRunnerTag task_runner_; ///< 任务调度标签，用于异步操作

    std::unique_ptr<crypto::Crypto> crypto_; ///< 加密模块
    std::unique_ptr<compress::Compression> compression_; ///< 压缩模块

    std::unique_ptr<MmapAux> main_mmap_cache_; ///< 主缓存映射内存
    std::unique_ptr<MmapAux> slave_mmap_cache_; ///< 从缓存映射内存

    std::filesystem::path log_file_path_; ///< 当前日志文件路径
    std::string client_public_key_; ///< 客户端公钥副本
    std::string compress_buffer_; ///< 压缩数据缓存
    std::string encryption_buffer_; ///< 加密数据缓存

    std::atomic<bool> is_slave_free_; ///< 从缓存是否空闲标志
};
} // namespace logger