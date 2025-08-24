#include "aes_crypto.h"

#include "cryptopp/aes.h"
#include "cryptopp/cryptlib.h"
#include "cryptopp/filters.h"
#include "cryptopp/modes.h"
#include "cryptopp/osrng.h"
#include "cryptopp/hex.h"

#include "internal_log.h"

// 生成随机二进制 AES key（16 字节）
std::string logger::crypto::AesCrypto::GenerateKey() {
    CryptoPP::AutoSeededRandomPool random;
    CryptoPP::byte key[CryptoPP::AES::DEFAULT_KEYLENGTH];
    random.GenerateBlock(key, sizeof(key));
    return {reinterpret_cast<const char*>(key), sizeof(key)};
}

// 生成随机二进制 IV（16 字节）
std::string logger::crypto::AesCrypto::GenerateIv() {
    CryptoPP::AutoSeededRandomPool random;
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
    random.GenerateBlock(iv, sizeof(iv));
    return {reinterpret_cast<const char*>(iv), sizeof(iv)};
}

// 构造函数
logger::crypto::AesCrypto::AesCrypto(std::string key)
    : key_(std::move(key)) {
}

// 加密，前置随机 IV
void logger::crypto::AesCrypto::Encrypt(const void* input, size_t input_size, std::string& output) {
    const std::string iv = GenerateIv();
    LOG_INFO("encrypt shared key: {}", BinaryKeyToHex(key_));
    LOG_INFO("encrypt iv:{}", BinaryKeyToHex(iv));
    output.clear();
    output.reserve(CryptoPP::AES::BLOCKSIZE + input_size + 16);
    output.append(iv); // IV 前置

    CryptoPP::AESEncryption encryption(reinterpret_cast<const CryptoPP::byte*>(key_.data()), key_.size());
    CryptoPP::CBC_Mode_ExternalCipher::Encryption cbc_encryption(
        encryption, reinterpret_cast<const CryptoPP::byte*>(iv.data()));

    CryptoPP::StreamTransformationFilter stf_encryptor(cbc_encryption, new CryptoPP::StringSink(output));
    stf_encryptor.Put(static_cast<const CryptoPP::byte*>(input), input_size);
    stf_encryptor.MessageEnd();
    LOG_INFO("after encrypt: {}", BinaryKeyToHex(output));
}

// 解密，从前 16 字节提取 IV
void logger::crypto::AesCrypto::Decrypt(const void* input, size_t input_size, std::string& output) {
    if (input_size < CryptoPP::AES::BLOCKSIZE) {
        return;
    }



    std::string iv(static_cast<const char*>(input), CryptoPP::AES::BLOCKSIZE);
    LOG_INFO("Decrypt shared key: {}",BinaryKeyToHex(key_));
    LOG_INFO("Decrypt iv:{}", BinaryKeyToHex(iv));
    LOG_INFO("before decrypt: {}", BinaryKeyToHex(std::string(reinterpret_cast<const char*>(input),input_size)));

    const auto* secret_text = static_cast<const CryptoPP::byte*>(input) + CryptoPP::AES::BLOCKSIZE;
    input_size -= CryptoPP::AES::BLOCKSIZE;


    CryptoPP::AES::Decryption decryption(reinterpret_cast<const CryptoPP::byte*>(key_.data()), key_.size());
    CryptoPP::CBC_Mode_ExternalCipher::Decryption cbc_decryption(
        decryption, reinterpret_cast<const CryptoPP::byte*>(iv.data()));

    CryptoPP::StreamTransformationFilter stf_decrypter(cbc_decryption, new CryptoPP::StringSink(output));

    stf_decrypter.Put(secret_text, input_size);
    stf_decrypter.MessageEnd();
}

// 获取 key 的十六进制表示
std::string logger::crypto::AesCrypto::GetKeyHex() const {
    return BinaryKeyToHex(key_);
}

// 设置二进制 key
void logger::crypto::AesCrypto::SetKey(const std::string& key) {
    key_ = key;
}