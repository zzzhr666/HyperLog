#include "zstd_compress.h"

static bool Compressed(const void* input, size_t input_size) {
    uint32_t value;
    std::memcpy(&value, input, sizeof(value));

    // 根据系统字节序检查前4个字节是否为Zstd magic number
    if constexpr (std::endian::native == std::endian::little) {
        constexpr uint32_t magic_number = 0xFD2FB528;
        return value == magic_number;
    } else {
        constexpr uint32_t magic_number = 0x28B52FFD;
        return value == magic_number;
    }
}

logger::compress::ZstdCompress::ZstdCompress()
        : cctx_(ZSTD_createCCtx()), dctx_(ZSTD_createDCtx()) {
    // 设置压缩等级为 5
    ZSTD_CCtx_setParameter(cctx_.get(), ZSTD_c_compressionLevel, 5);
}

logger::compress::ZstdCompress::~ZstdCompress() = default;

void logger::compress::ZstdCompress::ResetStream() {
    if (cctx_ != nullptr) {
        // 重置压缩上下文，仅清除会话状态
        ZSTD_CCtx_reset(cctx_.get(), ZSTD_reset_session_only);
    }
}

void logger::compress::ZstdCompress::ResetUncompressStream_() {
    if (dctx_ != nullptr) {
        // 重置解压上下文，仅清除会话状态
        ZSTD_DCtx_reset(dctx_.get(), ZSTD_reset_session_only);
    }
}

size_t logger::compress::ZstdCompress::CompressBound(size_t input_size) {
    return ZSTD_compressBound(input_size);
}

size_t logger::compress::ZstdCompress::Compress(const void* input, size_t input_size, void* output,
                                                size_t output_size) {
    if (input == nullptr || input_size == 0) {
        return 0;
    }

    ZSTD_inBuffer input_buffer = {input, input_size, 0};
    ZSTD_outBuffer output_buffer = {output, output_size, 0};

    // 循环压缩输入数据
    while (input_buffer.pos < input_buffer.size) {
        size_t ret = ZSTD_compressStream2(cctx_.get(), &output_buffer, &input_buffer, ZSTD_e_continue);
        if (ZSTD_isError(ret)) return 0;
    }

    // flush 压缩数据
    while (true) {
        size_t ret = ZSTD_compressStream2(cctx_.get(), &output_buffer, &input_buffer, ZSTD_e_end);
        if (ZSTD_isError(ret)) {
            return 0;
        }
        if (ret == 0) {
            break;
        }
    }

    return output_buffer.pos; // 实际压缩长度
}

std::string logger::compress::ZstdCompress::Decompress(const void* data, size_t size) {
    if (data == nullptr || size < 4 || !Compressed(data, size)) {
        return {};
    }

    ResetUncompressStream_();

    std::string output;
    ZSTD_inBuffer input_buffer = {data, size, 0};
    std::vector<char> tmp_buffer(4096);

    // 循环解压输入数据
    while (input_buffer.pos < input_buffer.size) {
        ZSTD_outBuffer outputs_buffer = {static_cast<void*>(tmp_buffer.data()), tmp_buffer.size(), 0};
        size_t ret = ZSTD_decompressStream(dctx_.get(), &outputs_buffer, &input_buffer);
        if (ZSTD_isError(ret)) {
            return {};
        }

        // 将解压数据追加到 output
        output.append(tmp_buffer.data(), outputs_buffer.pos);

        if (ret == 0 && input_buffer.pos == input_buffer.size) {
            break;
        }
    }
    return output;
}
