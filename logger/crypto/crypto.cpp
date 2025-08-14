
#include "crypto.h"

#include "cryptopp/aes.h"
#include "cryptopp/cryptlib.h"
#include "cryptopp/eccrypto.h"
#include "cryptopp/filters.h"
#include "cryptopp/hex.h"
#include "cryptopp/oids.h"
#include "cryptopp/osrng.h"


logger::crypto::Crypto::~Crypto() = default;


std::tuple<std::string, std::string> logger::crypto::GenerateEcdhKey() {
    // 创建安全随机数生成器
    CryptoPP::AutoSeededRandomPool random;

    // 初始化 ECDH 域（使用 secp256r1 曲线）
    CryptoPP::ECDH<CryptoPP::ECP>::Domain dh(CryptoPP::ASN1::secp256r1());

    // 分配私钥和公钥缓冲区
    CryptoPP::SecByteBlock priv(dh.PrivateKeyLength());
    CryptoPP::SecByteBlock pub(dh.PublicKeyLength());

    // 生成密钥对
    dh.GenerateKeyPair(random, priv, pub);

    // 转为 std::string 并返回 <私钥, 公钥>
    return {std::string(reinterpret_cast<const char*>(priv.data()), priv.size()),
            std::string(reinterpret_cast<const char*>(pub.data()), pub.size())};
}

std::string logger::crypto::GenerateEcdhSharedSecret(
        const std::string& client_private,
        const std::string& server_public) {
    // 创建安全随机数生成器（Crypto++ AutoSeededRandomPool）
    CryptoPP::AutoSeededRandomPool random;

    // 初始化 ECDH 域，使用 secp256r1 曲线
    CryptoPP::ECDH<CryptoPP::ECP>::Domain dh(CryptoPP::ASN1::secp256r1());

    // 分配缓冲区用于存储计算得到的共享密钥
    CryptoPP::SecByteBlock shared(dh.AgreedValueLength());

    // 将客户端私钥和服务端公钥转换为 CryptoPP 的 SecByteBlock 格式
    CryptoPP::SecByteBlock priv(reinterpret_cast<const CryptoPP::byte*>(client_private.data()), client_private.size());
    CryptoPP::SecByteBlock pub(reinterpret_cast<const CryptoPP::byte*>(server_public.data()), server_public.size());

    // 使用 ECDH 计算共享密钥
    // 如果计算失败，抛出异常
    if (!dh.Agree(shared, priv, pub)) {
        throw std::runtime_error("Failed to reach shared secret.");
    }

    // 将共享密钥转换为 std::string 返回（可能包含零字节）
    return {reinterpret_cast<const char*>(shared.data()), shared.size()};
}

std::string logger::crypto::BinaryKeyToHex(const std::string& binary_key) {
    // 用于存储输出的十六进制字符串
    std::string hex_key;

    // 创建 Hex 编码器
    CryptoPP::HexEncoder hex_encoder;

    // 将 HexEncoder 输出附加到 hex_key 上
    hex_encoder.Attach(new CryptoPP::StringSink(hex_key));

    // 将二进制数据写入 HexEncoder
    hex_encoder.Put(reinterpret_cast<const CryptoPP::byte*>(binary_key.data()), binary_key.size());

    // 通知编码器数据结束，刷新缓冲区
    hex_encoder.MessageEnd();

    // 返回转换后的十六进制字符串
    return hex_key;
}

std::string logger::crypto::HexKeyToBinary(const std::string& hex_key) {
    // 用于存储解码后的二进制密钥
    std::string binary_key;

    // 创建 Hex 解码器
    CryptoPP::HexDecoder hex_decoder;

    // 将 HexDecoder 输出附加到 binary_key
    hex_decoder.Attach(new CryptoPP::StringSink(binary_key));

    // 将十六进制字符串写入 HexDecoder进行解码
    hex_decoder.Put(reinterpret_cast<const CryptoPP::byte*>(hex_key.data()), hex_key.size());

    // 通知解码器输入结束，刷新缓冲区
    hex_decoder.MessageEnd();

    // 返回解码后的二进制密钥
    return binary_key;
}



