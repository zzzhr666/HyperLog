#include "default_formatter.h"

// 格式化日志消息并追加到缓冲区
void logger::DefaultFormatter::Format(LogMessage const& log_msg, MemoryBuffer* dest_buffer) {
    // 获取当前时间并格式化为字符串
    auto now = std::chrono::system_clock::now();
    std::string time_str = fmt::format("{:%Y-%m-%d %H:%M:%S}", now);

    // 组合日志内容，包括时间、等级、文件名:行号、进程ID:线程ID和消息
    std::string formatted = fmt::format("[{}] [{}] [{}:{}] [{}:{}] {}",
                                        time_str,
                                        LevelStrings[static_cast<int>(log_msg.level)],
                                        log_msg.location.file_name(), log_msg.location.line(),
                                        GetProcessId(), GetThreadId(),
                                        log_msg.message);

    // 追加到目标缓冲区
    dest_buffer->append(formatted);
}
