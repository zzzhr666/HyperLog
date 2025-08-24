#include "gtest/gtest.h"
#include "compress/zstd_compress.h"
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace logger::compress;

class ZstdCompressBinaryTest : public ::testing::Test {
protected:
    void SetUp() override {
        compressor = std::make_unique<ZstdCompress>();
    }

    void TearDown() override {
        compressor.reset();
    }

    std::unique_ptr<ZstdCompress> compressor;

    // 打印二进制数据前 N 个字节（十六进制）
    void LogBinaryPrefix(const std::string& data, size_t max_bytes = 32) {
        std::ostringstream oss;
        size_t n = std::min(data.size(), max_bytes);
        for (size_t i = 0; i < n; ++i) {
            oss << std::hex << std::setw(2) << std::setfill('0')
                << (static_cast<unsigned int>(static_cast<unsigned char>(data[i]))) << " ";
        }
        if (data.size() > max_bytes) oss << "...";
        std::cout << "[DEBUG] BinaryData(size=" << data.size() << "): " << oss.str() << std::endl;
    }
};

// 测试二进制数据压缩/解压一致性
TEST_F(ZstdCompressBinaryTest, BinaryCompressDecompress) {
    // 构造二进制字符串，包含0x00、0xFF等特殊字节
    std::string binary_data = "\x01\x02\x00\xFF\x10\x20\x30\x00\xAA\xBB\xCC\x00";

    compressor->ResetStream();
    size_t bound = compressor->CompressBound(binary_data.size());
    std::vector<char> compressed(bound);

    size_t compressed_size = compressor->Compress(binary_data.data(), binary_data.size(),
                                                  compressed.data(), compressed.size());
    ASSERT_GT(compressed_size, 0);

    std::string decompressed = compressor->Decompress(compressed.data(), compressed_size);

    // 打印压缩前后前16个字节方便调试
    LogBinaryPrefix(binary_data, 16);
    LogBinaryPrefix(decompressed, 16);

    EXPECT_EQ(decompressed.size(), binary_data.size());
    EXPECT_EQ(decompressed, binary_data);
}

// 测试大二进制数据（1MB）压缩/解压
TEST_F(ZstdCompressBinaryTest, LargeBinaryData) {
    std::string large_data(1024*1024, '\xAA'); // 1MB 全是 0xAA
    compressor->ResetStream();
    size_t bound = compressor->CompressBound(large_data.size());
    std::vector<char> compressed(bound);

    size_t compressed_size = compressor->Compress(large_data.data(), large_data.size(),
                                                  compressed.data(), compressed.size());
    ASSERT_GT(compressed_size, 0);

    std::string decompressed = compressor->Decompress(compressed.data(), compressed_size);
    EXPECT_EQ(decompressed.size(), large_data.size());
    EXPECT_EQ(decompressed, large_data);
}
