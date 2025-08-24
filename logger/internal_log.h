#pragma once

#include "fmt/core.h"
#include "fmt/chrono.h"
#include "log_defs.h"
#include "utils/system_utils.h"

#ifndef  INTERNAL_LOG
#define INTERNAL_LOG false
#endif


constexpr bool enable_internal_log = INTERNAL_LOG;

template <typename... Args>
void internal_log(logger::LogLevel level,
                         logger::SourceLocation location,
                         fmt::format_string<Args...> format_str,
                         Args&&... args
                         ) {
    if constexpr (enable_internal_log) {
        auto now = std::chrono::system_clock::now();
        std::string time_str = fmt::format("{:%Y-%m-%d %H:%M:%S}", now);
        std::string msg = fmt::format(format_str, std::forward<Args>(args)...);
        fmt::print("[{}] [{}] [{}:{}] [{}:{}] {}\n",
                   time_str,
                   logger::LevelStrings[static_cast<int>(level)],
                   location.file_name(), location.line(),
                   logger::GetProcessId(), logger::GetThreadId(),
                   msg);
        fflush(stdout);
    }
}





#define LOG_INFO(...) internal_log(logger::LogLevel::kInfo,logger::SourceLocation(),__VA_ARGS__)
#define LOG_DEBUG(...) internal_log(logger::LogLevel::kDebug,logger::SourceLocation(),__VA_ARGS__)
#define LOG_ERROR(...) internal_log(logger::LogLevel::kError,logger::SourceLocation(),__VA_ARGS__)


