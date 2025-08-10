#include "console_sinks.h"

#include "formatter/default_formatter.h"


logger::ConsoleSinks::ConsoleSinks()
    : formatter_(std::make_unique<DefaultFormatter>()) {
}

// 设置新的格式化器
void logger::ConsoleSinks::SetFormatter(std::unique_ptr<Formatter> formatter) {
    formatter_ = std::move(formatter);
}

// 格式化日志并打印到控制台
void logger::ConsoleSinks::Log(LogMessage const& msg) {
    MemoryBuffer buffer;
    formatter_->Format(msg, &buffer);
    fmt::print("{}\n", buffer);
}
