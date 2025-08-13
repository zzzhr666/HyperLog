#pragma once

#include <string>

namespace logger::compress {

/**
 * @brief 压缩/解压缩接口抽象类
 *
 * 定义了日志系统中数据压缩与解压缩的统一接口，方便扩展不同的压缩算法
 * （例如 zlib、zstd 等）。
 *
 * 所有压缩算法实现类需要继承该类并实现其中的纯虚函数。
 */
    class Compression {
    public:
        virtual ~Compression() = default;

        /**
         * @brief 压缩数据
         * @param input      输入数据指针
         * @param input_size 输入数据大小（字节）
         * @param output     压缩结果存放的缓冲区指针
         * @param output_size 缓冲区大小（字节）
         * @return 压缩后的实际数据大小（字节），0 表示失败
         */
        virtual size_t Compress(const void* input, size_t input_size,
                                void* output, size_t output_size) = 0;

        /**
         * @brief 计算指定输入数据在最坏情况下所需的压缩缓冲区大小
         * @param input_size 输入数据大小（字节）
         * @return 压缩缓冲区的最大可能大小（字节）
         */
        virtual size_t CompressBound(size_t input_size) = 0;

        /**
         * @brief 解压缩数据
         * @param data 压缩数据指针
         * @param size 压缩数据大小（字节）
         * @return 解压缩后的字符串数据
         */
        virtual std::string Decompress(const void* data, size_t size) = 0;


        /**
         * @brief 重置压缩/解压缩流状态
         *
         * 清空内部缓冲区并重置上下文，以便处理新的数据流。
         * 无状态实现可留空。
         */
        virtual void ResetStream() = 0;
    };


} // namespace logger::compress
