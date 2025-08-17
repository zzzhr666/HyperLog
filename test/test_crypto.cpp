#include "crypto/aes_crypto.h"
#include "gtest/gtest.h"

#include <string>
#include <iostream>
#include <iomanip>

using namespace logger::crypto;

void PrintHex(const std::string& label, const std::string& data) {
    std::cout << label << " (hex, size=" << data.size() << "): ";
    for (unsigned char c : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c;
    }
    std::cout << std::dec << std::endl;
}

void PrintString(const std::string& label, const std::string& data) {
    std::cout << label << " (size=" << data.size() << "): " << data << std::endl;
}

TEST(AesCryptoTest, EncryptDecryptBinary) {
    std::string key = AesCrypto::GenerateKey();
    AesCrypto aes(key);

    std::cout << "AES Key (hex): " << aes.GetKeyHex() << std::endl;

    std::string plaintext = "Hello, Crypto++ AES-CBC!";
    PrintString("Plaintext", plaintext);

    std::string ciphertext;
    std::string decrypted;

    aes.Encrypt(plaintext.data(), plaintext.size(), ciphertext);
    PrintHex("Ciphertext with IV", ciphertext);

    EXPECT_GT(ciphertext.size(), plaintext.size()); // IV + padding 后长度大于原文

    aes.Decrypt(ciphertext.data(), ciphertext.size(), decrypted);
    PrintString("Decrypted text", decrypted);

    EXPECT_EQ(decrypted, plaintext);
}

TEST(AesCryptoTest, MultipleEncryptDecrypt) {
    std::string key = AesCrypto::GenerateKey();
    AesCrypto aes(key);

    std::string plaintext = "Testing multiple encrypt/decrypt cycles.";

    for (int i = 0; i < 5; ++i) {
        std::cout << "\n--- Cycle " << i + 1 << " ---\n";
        std::string ciphertext;
        std::string decrypted;

        aes.Encrypt(plaintext.data(), plaintext.size(), ciphertext);
        PrintHex("Ciphertext with IV", ciphertext);

        aes.Decrypt(ciphertext.data(), ciphertext.size(), decrypted);
        PrintString("Decrypted text", decrypted);

        EXPECT_EQ(decrypted, plaintext);
    }
}

TEST(AesCryptoTest, SetKeyFunctionality) {
    std::string key1 = AesCrypto::GenerateKey();
    std::string key2 = AesCrypto::GenerateKey();

    AesCrypto aes(key1);
    std::cout << "Initial AES Key (hex): " << aes.GetKeyHex() << std::endl;

    aes.SetKey(key2);
    std::cout << "Updated AES Key (hex): " << aes.GetKeyHex() << std::endl;

    std::string plaintext = "Testing SetKey functionality.";
    PrintString("Plaintext", plaintext);

    std::string ciphertext;
    aes.Encrypt(plaintext.data(), plaintext.size(), ciphertext);
    PrintHex("Ciphertext with IV", ciphertext);

    std::string decrypted;
    aes.Decrypt(ciphertext.data(), ciphertext.size(), decrypted);
    PrintString("Decrypted text", decrypted);

    EXPECT_EQ(decrypted, plaintext);
    EXPECT_EQ(aes.GetKeyHex(), BinaryKeyToHex(key2));
}

