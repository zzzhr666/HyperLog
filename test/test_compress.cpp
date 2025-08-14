#include "gtest/gtest.h"
#include "compress/zlib_compress.h"
#include <iostream>
#include <vector>

using namespace logger::compress;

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

    for (int i = 0; i < 5; ++i) { // 循环多次压缩解压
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

        size_t compressed_size = compressor.Compress(input.data() + i, current_chunk, compressed.data(), max_output_size);
        std::string output = compressor.Decompress(compressed.data(), compressed_size);
        total_output += output;
    }

    EXPECT_EQ(input, total_output);
}
