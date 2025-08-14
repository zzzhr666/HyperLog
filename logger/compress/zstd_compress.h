#pragma once

#include <zstd.h>
#include <cstring>
#include <bit>
#include <memory>
#include <vector>
#include "compress.h"

namespace logger::compress {

struct CctxDeleter {
    void operator()(ZSTD_CCtx* ptr) {
        if (ptr != nullptr) {
            ZSTD_freeCCtx(ptr);
        }
    }
};

struct DctxDeleter {
    void operator()(ZSTD_DCtx* ptr) {
        if (ptr != nullptr) {
            ZSTD_freeDCtx(ptr);
        }
    }
};

class ZstdCompress : public Compression {
public:
    ZstdCompress();
    ~ZstdCompress() override;

    size_t Compress(const void* input, size_t input_size, void* output, size_t output_size) override;

    size_t CompressBound(size_t input_size) override;

    std::string Decompress(const void* data, size_t size) override;

    void ResetStream() override;

private:
    void ResetUncompressStream_();

private:
    std::unique_ptr<ZSTD_CCtx,CctxDeleter> cctx_;
    std::unique_ptr<ZSTD_DCtx,DctxDeleter> dctx_;
};
}