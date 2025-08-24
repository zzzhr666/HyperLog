#pragma once


#include <memory>
#include <atomic>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

#include "log_defs.h"
#include "log_msg.h"
#include "formatter/formatter.h"
#include "sinks/sinks.h"
#include "internal_log.h"

namespace logger {
class LogSink;
using SinkPtr = std::shared_ptr<LogSink>;
using SinkPtrList = std::initializer_list<SinkPtr>;

class LogHandle {
public:
    explicit LogHandle(SinkPtr sink);

    LogHandle(SinkPtrList sinks);

    template <typename It>
    LogHandle(It begin, It end)
        : LogHandle(SinkPtrList(begin, end)) {
    }

    ~LogHandle() = default;

    LogHandle(LogHandle const&) = delete;

    LogHandle& operator=(LogHandle const&) = delete;

    void SetLevel(LogLevel level);

    [[nodiscard]] LogLevel GetLevel() const;

    void Log(LogLevel level, std::string_view message,SourceLocation loc = SourceLocation());

protected:
    [[nodiscard]] bool ShouldLog(LogLevel level) const noexcept;

    void Log_(LogMessage const& msg);

private:
    std::atomic<LogLevel> log_level_;
    std::vector<SinkPtr> sinks_;
};
}