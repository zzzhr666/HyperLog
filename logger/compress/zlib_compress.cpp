

#include "zlib_compress.h"


/**
 * @brief 检查输入数据是否使用过 zlib 压缩
 *
 * 通过判断数据前两个字节的魔数来识别是否为 zlib 压缩数据。
 * 支持的魔数包括常见的 zlib 压缩头：
 * - 0x789C
 * - 0x78DA
 * - 0x785E
 * - 0x7801
 *
 * @param input 指向待检查数据的指针
 * @param size 数据长度（字节）
 * @return true 数据已使用 zlib 压缩
 * @return false 数据未压缩或输入无效
 */
static bool Compressed(const void* input, size_t size) {
    if (input == nullptr || size < 2) {
        return false;
    }

    auto magic_ptr = static_cast<uint16_t const*>(input);
    uInt magic = *magic_ptr;
    if (magic == 0x9c78 ||magic == 0xda78 || magic == 0x5e78 || magic == 0x0178) {
        return true;
    }
    return false;
}


/** @brief 重置并初始化压缩流
* 创建一个新的 z_stream，设置默认内存分配器和空输入/输出，
* 并用 deflateInit2 初始化压缩状态。
* 如果初始化失败，则释放资源。
*/

void logger::compress::ZlibCompress::ResetStream() {
    compress_stream_ = std::unique_ptr<z_stream, ZStreamDeflateDeleter>(new z_stream());

    compress_stream_->zfree = Z_NULL;
    compress_stream_->zalloc = Z_NULL;
    compress_stream_->opaque = Z_NULL;
    compress_stream_->avail_in = 0;
    compress_stream_->next_in = Z_NULL;

    int ret = deflateInit2(compress_stream_.get(), Z_BEST_COMPRESSION, Z_DEFLATED, MAX_WBITS, MAX_MEM_LEVEL,
                           Z_DEFAULT_STRATEGY);

    if (ret != Z_OK) {
        compress_stream_.reset();
    }
}

/**
 * @brief 重置并初始化解压缩流
 *
 * 创建一个新的 z_stream 对象，用于解压缩（inflate），
 * 设置默认内存分配器和空输入缓冲区，并调用 inflateInit2 初始化状态。
 * 如果初始化失败，则释放资源，保证对象处于安全状态。
 */
void logger::compress::ZlibCompress::ResetUncompressStream_() {
    decompress_stream_ = std::unique_ptr<z_stream, ZStreamInflateDeleter>(new z_stream());

    decompress_stream_->zalloc = Z_NULL;
    decompress_stream_->zfree = Z_NULL;
    decompress_stream_->opaque = Z_NULL;
    decompress_stream_->avail_in = 0;
    decompress_stream_->next_in = Z_NULL;

    int ret = inflateInit2(decompress_stream_.get(), MAX_WBITS);
    if (ret != Z_OK) {
        decompress_stream_.reset();
    }
}

size_t logger::compress::ZlibCompress::CompressBound(size_t input_size) {
    return compressBound(input_size);
}

/**
 * @brief 使用 zlib 对输入数据进行压缩
 *
 * @param input       输入数据指针
 * @param input_size  输入数据大小（字节）
 * @param output      输出缓冲区指针
 * @param output_size 输出缓冲区大小（字节）
 * @return 压缩后的字节数，0 表示失败
 *
 * 说明：
 *  - 使用已初始化的 compress_stream_ 进行流式压缩
 *  - 循环处理 Z_BUF_ERROR，保证输出尽可能多的压缩数据
 *  - flush 模式为 Z_SYNC_FLUSH，保证流不结束
 */

size_t logger::compress::ZlibCompress::Compress(const void* input, size_t input_size,
                                                void* output, size_t output_size) {
    if (input == nullptr || output == nullptr) {
        return 0;
    }
    if (compress_stream_ == nullptr) {
        return 0;
    }

    compress_stream_->next_in = const_cast<Bytef*>(static_cast<const Bytef*>(input));
    compress_stream_->avail_in = static_cast<uInt>(input_size);
    compress_stream_->next_out = static_cast<Bytef*>(output);
    compress_stream_->avail_out = static_cast<uInt>(output_size);

    int ret = Z_OK;
    do {
        ret = deflate(compress_stream_.get(), Z_SYNC_FLUSH);
        if (ret != Z_OK && ret != Z_BUF_ERROR && ret != Z_STREAM_END) {
            return 0;
        }
    } while (ret == Z_BUF_ERROR);

    size_t output_length = output_size - compress_stream_->avail_out;
    return output_length;
}

/**
 * @brief 对 zlib 压缩数据进行解压
 *
 * 如果数据已压缩，则重置并初始化解压流 decompress_stream_。
 * 循环调用 inflate() 逐块解压（每块 4096 字节），
 * flush 模式为 Z_SYNC_FLUSH，直到解压完成（Z_STREAM_END）。
 * 使用 std::vector 缓冲区并预分配输出字符串，提高性能。
 *
 * @param data 指向待解压数据的指针
 * @param size 数据大小（字节）
 * @return 解压后的字符串，若解压失败返回空字符串
 */
std::string logger::compress::ZlibCompress::Decompress(const void* data, size_t size) {
    if (data == nullptr) {
        return {};
    }

    if (Compressed(data, size)) {
        ResetUncompressStream_();
    }

    if (decompress_stream_ == nullptr) {
        return {};
    }

    decompress_stream_->next_in = const_cast<Bytef*>(static_cast<const Bytef*>(data));
    decompress_stream_->avail_in = static_cast<uInt>(size);

    std::string output;
    output.reserve(size * 2);
    constexpr size_t BUFFER_SIZE = 4096;
    std::vector<char> buffer(BUFFER_SIZE);


    while(decompress_stream_->avail_in > 0){
        decompress_stream_->next_out = reinterpret_cast<Bytef*>(buffer.data());
        decompress_stream_->avail_out = buffer.size();

        int ret = inflate(decompress_stream_.get(),Z_SYNC_FLUSH);

        if(ret != Z_OK && ret != Z_STREAM_END){
            return {};
        }

        output.append(buffer.data(),buffer.size()-decompress_stream_->avail_out);
    }
    return output;

}





