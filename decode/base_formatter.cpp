
#include <chrono>
#include "decode_formatter.h"
#include "base_formatter.h"

void LogLevelFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(logger::LevelStrings[static_cast<int>(msg.level())]);
}


void AggregateFormatter::AddCh(char ch) {
    str_ += ch;
}

void AggregateFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(str_);
}

void TimestampDateFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    auto time_point = std::chrono::system_clock::time_point{std::chrono::milliseconds(msg.timestamp())};
    std::string date_time_str = fmt::format("{:%Y-%m-%d %H:%M:%S}", time_point);
    buffer.append(date_time_str);
}

void TimestampSecondsFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(std::to_string(msg.timestamp() / 1000));
}


void TimestampMillisecondsFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(std::to_string(msg.timestamp()));
}

void ProcessIdFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(std::to_string(msg.pid()));
}

void ThreadIdFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(std::to_string(msg.tid()));
}

void LineFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(std::to_string(msg.line()));
}

void FuncNameFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(msg.func_name());
}

void FileNameFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(msg.file_name());
}

void LogInfoFormatter::Format(const EffectiveMsg& msg, std::string& buffer) {
    buffer.append(msg.log_info());
}
