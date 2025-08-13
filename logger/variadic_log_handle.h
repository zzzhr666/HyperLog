#pragma once

#include "log_handle.h"

namespace logger {

/**
 * 支持可变参数格式化日志的日志处理类。
 * 继承自 LogHandle，利用 fmt 库实现格式化输出。
 */
    class VariadicLogHandle : public LogHandle {
    public:
        /**
         * 带代码位置参数的格式化日志接口。
         * @tparam Args 格式化参数模板
         * @param loc 代码位置信息
         * @param level 日志等级
         * @param fmt_str 格式字符串
         * @param args 格式化参数
         */
        template<typename... Args>
        void Log(SourceLocation loc, LogLevel level, fmt::format_string<Args...> fmt_str, Args&& ... args) {
            Log_(loc, level, fmt_str, std::forward<Args>(args)...);
        }

        /**
         * 不带代码位置，使用默认位置的日志接口。
         * @tparam Args 格式化参数模板
         * @param level 日志等级
         * @param fmt_str 格式字符串
         * @param args 格式化参数
         */
        template<typename... Args>
        void Log(LogLevel level, fmt::format_string<Args...> fmt_str, Args&& ... args) {
            Log_(SourceLocation(), level, fmt_str, std::forward<Args>(args)...);
        }

    private:
        /**
         * 内部实现，格式化字符串并调用基类日志输出。
         * 会先判断日志等级是否允许输出。
         */
        template<typename... Args>
        void Log_(SourceLocation loc, LogLevel level, fmt::format_string<Args...> fmt_str, Args&& ... args) {
            if (ShouldLog(level)) {
                fmt::basic_memory_buffer<char, 256> buffer;  // 栈缓冲区，减少堆分配
                fmt::format_to(std::back_inserter(buffer), fmt_str, std::forward<Args>(args)...);
                LogMessage msg(level, {buffer.data(), buffer.size()}, loc);
                LogHandle::Log_(msg);
            }
        }
    };

}  // namespace logger
