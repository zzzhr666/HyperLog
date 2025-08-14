#pragma once

#include <tuple>
#include <memory>
#include <string>

namespace logger::crypto {

    /**
     * @brief 生成 ECDH 公私钥对
     * @return 返回一个 tuple，第一个元素为私钥，第二个元素为公钥
     */
    std::tuple<std::string, std::string> GenerateEcdhKey();

    /**
     * @brief 根据客户端私钥和服务器公钥生成共享密钥
     * @param client_private 客户端私钥
     * @param server_public 服务器公钥
     * @return 生成的共享密钥（字符串形式）
     */
    std::string GenerateEcdhSharedSecret(const std::string& client_private, const std::string& server_public);

    /**
     * @brief 将二进制密钥转换为十六进制字符串
     * @param binary_key 二进制形式的密钥
     * @return 十六进制表示的密钥
     */
    std::string BinaryKeyToHex(std::string const& binary_key);

    /**
     * @brief 将十六进制密钥字符串转换为二进制形式
     * @param hex_key 十六进制形式的密钥
     * @return 二进制表示的密钥
     */
    std::string HexKeyToBinary(std::string const& hex_key);

    /**
     * @brief 加密/解密抽象基类
     */
    class Crypto {
    public:
        virtual ~Crypto();

        /**
         * @brief 对输入数据进行加密
         * @param input 输入数据指针
         * @param input_size 输入数据大小
         * @param output 输出加密后的数据
         */
        virtual void Encrypt(const void* input, size_t input_size, std::string& output) = 0;

        /**
         * @brief 对输入数据进行解密
         * @param input 输入数据指针（加密数据）
         * @param input_size 输入数据大小
         * @param output 输出解密后的数据
         */
        virtual void Decrypt(const void* input, size_t input_size, std::string& output) = 0;
    };
}
