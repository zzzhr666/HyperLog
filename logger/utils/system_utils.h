#pragma once

#include <ctime>
#include <cstdint>
#include <string>

namespace logger {
    size_t GetPageSize();

    size_t GetProcessId();

    size_t GetThreadId();

    void LocalTime(std::tm* tm, std::time_t* now);
}
