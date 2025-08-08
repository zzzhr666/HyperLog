#include "file_utils.h"

size_t logger::fs::GetFileSize(const std::filesystem::path& file_path) {
    if (std::filesystem::exists(file_path)){
        return std::filesystem::file_size(file_path);
    }

    return 0;
}