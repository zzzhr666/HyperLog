#pragma once

#include <zstd.h>
#include <cstring>
#include <bit>
#include <memory>
#include <vector>
#include "compress.h"

namespace logger::compress {

/**
 * @brief 自定义删除器，用于 std::unique_ptr 管理 ZSTD_CCtx
 *
 * 当 unique_ptr 释放时，会自动调用 ZSTD_freeCCtx 释放压缩上下文资源
 */
struct CctxDeleter {
    void operator()(ZSTD_CCtx* ptr) {
        if (ptr != nullptr) {
            ZSTD_freeCCtx(ptr);
        }
    }
};

/**
 * @brief 自定义删除器，用于 std::unique_ptr 管理 ZSTD_DCtx
 *
 * 当 unique_ptr 释放时，会自动调用 ZSTD_freeDCtx 释放解压上下文资源
 */
struct DctxDeleter {
    void operator()(ZSTD_DCtx* ptr) {
        if (ptr != nullptr) {
            ZSTD_freeDCtx(ptr);
        }
    }
};

class ZstdCompress : public Compression {
public:
    /**
 * @brief 构造函数，初始化 Zstd 压缩/解压上下文
 *
 * 默认压缩等级设置为 5，平衡压缩速度和压缩率
 */
    ZstdCompress();

    ~ZstdCompress() override;

    /**
 * @brief 压缩数据
 * @param input 待压缩数据指针
 * @param input_size 输入数据大小
 * @param output 输出缓冲区指针
 * @param output_size 输出缓冲区大小
 * @return 返回实际压缩后的字节数，如果压缩失败返回 0
 *
 * 循环压缩输入数据，并在最后刷新压缩流确保所有数据写入输出缓冲区
 */
    size_t Compress(const void* input, size_t input_size, void* output, size_t output_size) override;

    /**
 * @brief 获取压缩后最大可能长度
 * @param input_size 输入数据长度
 * @return 压缩后可能的最大长度
 *
 * 用于提前分配输出缓冲区
 */
    size_t CompressBound(size_t input_size) override;

    /**
 * @brief 解压数据
 * @param data 压缩数据指针
 * @param size 压缩数据大小
 * @return 返回解压后的 std::string，如果解压失败返回空字符串
 *
 * 循环读取压缩流，将解压结果追加到输出字符串
 */
    std::string Decompress(const void* data, size_t size) override;
/**
 * @brief 重置压缩上下文，用于复用 ZSTD_CCtx
 */
    void ResetStream() override;

private:
/**
 * @brief 重置解压上下文，用于复用 ZSTD_DCtx
 */
    void ResetUncompressStream_();

private:
    std::unique_ptr<ZSTD_CCtx,CctxDeleter> cctx_;
    std::unique_ptr<ZSTD_DCtx,DctxDeleter> dctx_;
};
}