#pragma once

#include "crypto.h"

namespace logger::crypto {

/**
 * @brief AES 对称加密/解密工具类
 *
 * 提供 AES 加密和解密功能，使用 CBC 模式，支持随机生成密钥和 IV。
 * 内部使用二进制 key 和 IV，加密时随机生成 IV 并前置在密文前 16 字节。
 */
class AesCrypto final : public Crypto {

public:

    /**
     * @brief 构造 AES 对象
     * @param key 二进制密钥（16/24/32 字节）
     */
    explicit AesCrypto(std::string key);

    ~AesCrypto() override = default;

    /**
     * @brief 生成随机 AES 二进制密钥
     * @return 二进制密钥字符串（16 字节）
     */
    static std::string GenerateKey();

    /**
     * @brief 生成随机 AES 初始化向量 (IV)
     * @return 二进制 IV 字符串（16 字节）
     */
    static std::string GenerateIv();

    /**
     * @brief 使用当前密钥和 IV 解密数据
     *
     * 从输入密文前 16 字节提取 IV，使用 CBC 模式解密。
     *
     * @param input 输入密文数据指针
     * @param input_size 输入数据长度
     * @param output 输出明文字符串（二进制）
     */
    void Decrypt(const void* input, size_t input_size, std::string& output) override;

    /**
     * @brief 使用当前密钥和 IV 加密数据
     *
     * 随机生成 IV，并将 IV 前置在输出密文开头（前 16 字节）。
     *
     * @param input 输入明文数据指针
     * @param input_size 输入数据长度
     * @param output 输出密文字符串（前 16 字节为 IV）
     */
    void Encrypt(const void* input, size_t input_size, std::string& output) override;

    /**
     * @brief 获取当前 AES key 的十六进制表示
     * @return Hex 编码的 key 字符串（仅用于展示或存储）
     */
    [[nodiscard]] std::string GetKeyHex() const;

    void SetKey(const std::string& key);

private:
    std::string key_; ///< AES 二进制密钥
};

} // namespace logger::crypto
