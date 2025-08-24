#include <iostream>
#include <fstream>
#include <fmt/core.h>
#include <memory>

#include "internal_log.h"
#include "logger/log_factory.h"
#include "sinks/effective_sinks.h"
#include "crypto/aes_crypto.h"


void log_example() {
    // 生成服务端 ECDH 密钥对
    auto [server_private_key, server_public_key] = logger::crypto::GenerateEcdhKey();

    // 保存公钥
    {
        std::ofstream pub_file("server_public.key", std::ios::binary);
        pub_file.write(server_public_key.data(), static_cast<int>(server_public_key.size()));
        std::cout << "Public key saved\n";
    }

    // 保存私钥
    {
        std::ofstream priv_file("server_private.key", std::ios::binary);
        priv_file.write(server_private_key.data(), static_cast<int>(server_private_key.size()));
        std::cout << "Private key saved\n";
    }

    // 立即读取并验证
    std::string read_pub, read_priv;
    {
        std::ifstream pub_file("server_public.key", std::ios::binary | std::ios::ate);
        size_t size = pub_file.tellg();
        pub_file.seekg(0);
        read_pub.resize(size);
        pub_file.read(&read_pub[0], static_cast<int>(size));
        std::cout << "Read public key size: " << read_pub.size() << " bytes\n";
    }

    {
        std::ifstream priv_file("server_private.key", std::ios::binary | std::ios::ate);
        size_t size = priv_file.tellg();
        priv_file.seekg(0);
        read_priv.resize(size);
        priv_file.read(&read_priv[0], static_cast<int>(size));
        std::cout << "Read private key size: " << read_priv.size() << " bytes\n";
    }

    if (server_public_key == read_pub) {
        std::cout << "✓ Public key OK\n";
    } else {
        std::cout << "✗ Public key CORRUPTED!\n";
    }

    if (server_private_key == read_priv) {
        std::cout << "✓ Private key OK\n";
    } else {
        std::cout << "✗ Private key CORRUPTED!\n";
    }

    if (server_public_key != read_pub || server_private_key != read_priv) {
        std::cout << "Key corruption detected! Exiting...\n";
        return;
    }

    LOG_INFO("log_example start.");

    // 配置日志
    logger::EffectiveSink::Config config;
    config.directory_path = "./log";
    config.file_prefix = "log_demo";
    config.interval_duration = std::chrono::minutes(1);
    config.public_key = server_public_key;

    {
        auto sink = std::make_shared<logger::EffectiveSink>(config);
        auto log_handle = std::make_shared<logger::LogHandle>(sink);

        // 多条日志示例
        log_handle->Log(logger::LogLevel::kInfo, "Test message for encryption");
        log_handle->Log(logger::LogLevel::kWarn, "Warning: something might be wrong");
        log_handle->Log(logger::LogLevel::kError, "Error: failed to open file 'config.yaml'");
        log_handle->Log(logger::LogLevel::kDebug, "Debug info: variable x = 42");
        log_handle->Log(logger::LogLevel::kInfo, "User login: user_id=12345, ip=192.168.1.100");
        log_handle->Log(logger::LogLevel::kInfo, "Processing request id=98765");

        // 模拟占位符混合使用的消息
        std::string msg_pattern = fmt::format("Pattern test: level=%l, time=%D, pid=%p, tid=%t, file=%F, func=%f, line=%#");
        log_handle->Log(logger::LogLevel::kInfo, msg_pattern);

        // 刷新日志
        sink->Flush();
    }

    LOG_INFO("log_example end.");
    std::cout << "Log example completed\n";
}
