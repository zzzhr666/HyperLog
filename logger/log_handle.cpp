#include "log_handle.h"


logger::LogHandle::LogHandle(SinkPtr sink)
    : log_level_(LogLevel::kInfo) {
    sinks_.push_back(std::move(sink));
}

logger::LogHandle::LogHandle(SinkPtrList sinks)
    : log_level_(LogLevel::kInfo) {
    for (auto& sink : sinks) {
        sinks_.push_back(sink);
    }
}

logger::LogLevel logger::LogHandle::GetLevel() const {
    return log_level_;
}

void logger::LogHandle::SetLevel(LogLevel level) {
    log_level_.store(level);
}

bool logger::LogHandle::ShouldLog(LogLevel level) const noexcept {
    return level >= log_level_ && !sinks_.empty();
}

void logger::LogHandle::Log_(LogMessage const& msg) {
    for (const auto& sink : sinks_) {
        sink->Log(msg);
    }
}

void logger::LogHandle::Log(LogLevel level,  std::string_view message,SourceLocation loc) {
    LOG_INFO("LogLevel:{}",LevelStrings[static_cast<int>(level)]);
    if (ShouldLog(level)) {
        LogMessage msg(level, message, loc);
        Log_(msg);
    }
}