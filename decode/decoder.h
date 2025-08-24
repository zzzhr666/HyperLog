#pragma once

#include <filesystem>
#include <memory>
#include <vector>
#include <fstream>

#include "crypto/aes_crypto.h"
#include "compress/zstd_compress.h"
#include "decode_formatter.h"

#include "sinks/effective_sinks.h"


namespace decoder {

/**
 * @brief Decoder 类用于解码使用 EffectiveSink 加密和压缩的日志文件
 *
 * 支持：
 * - 使用 AES + ECDH 共享密钥解密日志数据
 * - Zstd 压缩解压
 * - 自定义日志格式解析
 *
 * 典型使用流程：
 * 1. 构造 Decoder 并传入 DecodeConfig
 * 2. 可选调用 SetPattern 设置自定义日志格式
 * 3. 调用 DecodeFile 解码日志到输出文件
 */
    class Decoder {
    public:
        using ItemHeader = logger::detail::ItemHeader;
        using ChunkHeader = logger::detail::ChunkHeader;
        /**
         * @brief 解码器配置
         *
         * 包含待解码文件路径、输出文件路径、服务端私钥、日志格式等信息
         */
        struct DecodeConfig {
            std::filesystem::path file_path;        ///< 待解码的日志文件路径
            std::filesystem::path output_file_path; ///< 解码后的输出文件路径
            std::string private_key;                ///< 服务端私钥，用于生成共享密钥解密 AES 数据
            std::string pattern;                    ///< 自定义日志解析格式
        };

    public:
        /**
         * @brief 构造函数
         * @param config 解码配置
         */
        explicit Decoder(DecodeConfig config);

        ~Decoder() = default;

        /**
         * @brief 设置日志解析格式
         * @param pattern 日志格式字符串，例如 "[%l][%D:%S][%p:%t][%F:%f:%#]%v"
         */
        void SetPattern(const std::string& pattern);

        /**
         * @brief 解码文件
         *
         * 读取 input_file_path 文件，逐 Chunk 解码日志并写入 output_file_path
         */
        void DecodeFile();

        /**
         * @brief 将 EffectiveMsg 按自定义格式解析为字符串
         * @param msg 输入的日志消息
         * @param output 输出字符串
         */
        void FormatMessage(const EffectiveMsg& msg, std::string& output);

    private:
        /**
         * @brief 读取文件到内存
         * @param file_path 文件路径
         * @return 文件内容字符串
         * @throws runtime_error 打开或读取失败
         */
        static std::vector<char> ReadFile_(const std::filesystem::path& file_path);

        /**
         * @brief 解码单条日志项（Item）
         * @param input 输入加密压缩数据
         * @param input_size 数据长度
         * @param output 输出解码后的日志字符串
         */
        void DecodeItemData_(const void* input, size_t input_size, std::string& output);

        /**
         * @brief 解码单个 Chunk 数据
         * @param input 输入加密压缩 Chunk
         * @param input_size Chunk 大小
         * @param output 输出解码后的日志字符串
         */
        void DecodeChunkData_(const void* input, size_t input_size, std::string& output);

    private:
        DecodeConfig config_;                                ///< 解码配置
        std::unique_ptr<logger::compress::ZstdCompress> compression_; ///< 压缩解压工具
        std::unique_ptr<logger::crypto::AesCrypto> crypto_; ///< AES 加密解密工具
        std::unique_ptr<DecodeFormatter> decode_formatter_; ///< 日志格式解析器
    };

} // namespace decoder
