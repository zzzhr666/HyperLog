#include "gtest/gtest.h"
#include "compress/zlib_compress.h"
#include "compress/zstd_compress.h"
#include <iostream>
#include <vector>

using namespace logger::compress;

class ZstdCompressTest : public ::testing::Test {
protected:
    void SetUp() override {
        compressor = std::make_unique<ZstdCompress>();
    }

    void TearDown() override {
        compressor.reset();
    }

    std::unique_ptr<ZstdCompress> compressor;
};

// 测试压缩和解压是否正确
TEST_F(ZstdCompressTest, CompressDecompressCorrectness) {
    std::string original = "Hello, Zstd compression test!";

    // 压缩
    compressor->ResetStream();
    size_t bound = compressor->CompressBound(original.size());
    std::vector<char> compressed(bound);
    size_t compressed_size = compressor->Compress(
        original.data(), original.size(), compressed.data(), compressed.size()
        );

    ASSERT_GT(compressed_size, 0); // 压缩后大小应该大于0

    // 解压
    std::string decompressed = compressor->Decompress(compressed.data(), compressed_size);

    EXPECT_EQ(decompressed, original); // 解压后应该与原文一致
}

// 测试空数据解压返回空字符串
TEST_F(ZstdCompressTest, DecompressEmptyInput) {
    std::string decompressed = compressor->Decompress(nullptr, 0);
    EXPECT_TRUE(decompressed.empty());

    std::string data = "abc"; // 小于最小压缩长度
    decompressed = compressor->Decompress(data.data(), data.size());
    EXPECT_TRUE(decompressed.empty());
}

// 测试非压缩数据解压返回空字符串
TEST_F(ZstdCompressTest, DecompressNonCompressedData) {
    std::string nonCompressed = "this is not compressed data";
    std::string decompressed = compressor->Decompress(nonCompressed.data(), nonCompressed.size());
    EXPECT_TRUE(decompressed.empty());
}

// 测试压缩边界
TEST_F(ZstdCompressTest, CompressBound) {
    size_t bound1 = compressor->CompressBound(0);
    size_t bound2 = compressor->CompressBound(1024);

    EXPECT_GT(bound1, 0);
    EXPECT_GT(bound2, 0);
    EXPECT_GT(bound2, bound1);
}

// 测试空字符串压缩解压
TEST(ZlibCompressTest, EmptyString) {
    ZlibCompress compressor;
    compressor.ResetStream();

    std::string input = "";
    size_t input_size = input.size();

    size_t max_output_size = compressor.CompressBound(input_size);
    std::vector<char> compressed(max_output_size);

    size_t compressed_size = compressor.Compress(input.data(), input_size, compressed.data(), max_output_size);
    std::cout << "[DEBUG] Compressed size (empty): " << compressed_size << std::endl;

    std::string output = compressor.Decompress(compressed.data(), compressed_size);
    std::cout << "[DEBUG] Decompressed size (empty): " << output.size() << std::endl;

    EXPECT_EQ(input, output);
}

// 测试长字符串压缩解压
TEST(ZlibCompressTest, LongString) {
    ZlibCompress compressor;
    compressor.ResetStream();

    std::string input(10000, 'A'); // 10000个'A'
    size_t input_size = input.size();

    size_t max_output_size = compressor.CompressBound(input_size);
    std::vector<char> compressed(max_output_size);

    size_t compressed_size = compressor.Compress(input.data(), input_size, compressed.data(), max_output_size);
    std::cout << "[DEBUG] Compressed size (long): " << compressed_size << std::endl;

    std::string output = compressor.Decompress(compressed.data(), compressed_size);
    std::cout << "[DEBUG] Decompressed size (long): " << output.size() << std::endl;

    EXPECT_EQ(input, output);
}

// 测试重复压缩解压
TEST(ZlibCompressTest, RepeatedCompression) {
    ZlibCompress compressor;
    compressor.ResetStream();

    std::string input = "Repeat repeat repeat repeat repeat.";
    size_t input_size = input.size();

    for (int i = 0; i < 5; ++i) {
        // 循环多次压缩解压
        size_t max_output_size = compressor.CompressBound(input_size);
        std::vector<char> compressed(max_output_size);

        size_t compressed_size = compressor.Compress(input.data(), input_size, compressed.data(), max_output_size);
        std::string output = compressor.Decompress(compressed.data(), compressed_size);

        std::cout << "[DEBUG] Iteration " << i << ", compressed size: " << compressed_size
            << ", decompressed size: " << output.size() << std::endl;

        EXPECT_EQ(input, output);
    }
}

// 测试包含特殊字符的字符串
TEST(ZlibCompressTest, SpecialCharacters) {
    ZlibCompress compressor;
    compressor.ResetStream();

    std::string input = "Special chars: \n\t\r\x01\x02\xFF\x00";
    size_t input_size = input.size();

    size_t max_output_size = compressor.CompressBound(input_size);
    std::vector<char> compressed(max_output_size);

    size_t compressed_size = compressor.Compress(input.data(), input_size, compressed.data(), max_output_size);
    std::cout << "[DEBUG] Compressed size (special): " << compressed_size << std::endl;

    std::string output = compressor.Decompress(compressed.data(), compressed_size);
    std::cout << "[DEBUG] Decompressed size (special): " << output.size() << std::endl;

    EXPECT_EQ(input, output);
}

// 测试多段压缩解压（模拟分块数据）
TEST(ZlibCompressTest, ChunkedCompression) {
    ZlibCompress compressor;
    compressor.ResetStream();

    std::string input = "This is a long string that will be split into chunks for compression testing.";
    size_t input_size = input.size();
    size_t chunk_size = 10;

    std::string total_output;
    for (size_t i = 0; i < input_size; i += chunk_size) {
        size_t current_chunk = std::min(chunk_size, input_size - i);
        size_t max_output_size = compressor.CompressBound(current_chunk);
        std::vector<char> compressed(max_output_size);

        size_t compressed_size = compressor.Compress(input.data() + i, current_chunk, compressed.data(),
                                                     max_output_size);
        std::string output = compressor.Decompress(compressed.data(), compressed_size);
        total_output += output;
    }

    EXPECT_EQ(input, total_output);
}