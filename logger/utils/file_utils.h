#pragma once
#include <filesystem>
#include <cstdint>

namespace logger::fs{
    size_t GetFileSize(const std::filesystem::path& file_path);
}




