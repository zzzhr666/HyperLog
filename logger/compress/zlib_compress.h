#pragma once

#include <memory>
#include <vector>

#include <zlib.h>
#include "compress.h"

namespace logger::compress {

    /// 自定义删除器：释放 zlib 压缩流 (deflate) 的内部资源并销毁对象
    struct ZStreamDeflateDeleter {
        void operator()(z_stream* stream) {
            if (stream) {
                deflateEnd(stream);
                delete stream;
            }
        }
    };

    /// 自定义删除器：释放 zlib 解压流 (inflate) 的内部资源并销毁对象
    struct ZStreamInflateDeleter {
        void operator()(z_stream* stream) {
            if (stream) {
                inflateEnd(stream);
                delete stream;
            }
        }
    };

    /**
     * @brief 基于 zlib 的压缩/解压实现
     *
     * 封装 zlib 的 deflate/inflate 接口，实现统一的 Compression 接口，
     * 支持数据压缩、解压缩以及流状态重置。
     */
    class ZlibCompress final : public Compression {
    public:
        ~ZlibCompress() override = default;

        /// 压缩数据
        size_t Compress(const void* input, size_t input_size,
                        void* output, size_t output_size) override;

        /// 计算输入数据在最坏情况下的压缩缓冲区大小
        size_t CompressBound(size_t input_size) override;

        /// 解压缩数据
        std::string Decompress(const void* data, size_t size) override;

        /// 重置压缩/解压流状态
        void ResetStream() override;

    private:
        /// 重置解压流状态
        void ResetUncompressStream_();

    private:
        /// 压缩流 (deflate)
        std::unique_ptr<z_stream, ZStreamDeflateDeleter> compress_stream_;
        /// 解压流 (inflate)
        std::unique_ptr<z_stream, ZStreamInflateDeleter> decompress_stream_;
    };

} // namespace logger::compress
