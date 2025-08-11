#pragma once


#include <memory>

#include "formatter/formatter.h"
#include "log_defs.h"
#include "log_msg.h"

namespace logger {
class LogSink {
public:
    virtual ~LogSink() =default;

    virtual void Log(LogMessage const& msg) = 0;

    virtual void SetFormatter(std::unique_ptr<Formatter> formatter) = 0;

    virtual void Flush(){};
};
}
