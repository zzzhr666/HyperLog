#pragma once

#include "log_defs.h"

namespace logger {

struct LogMessage {
    LogMessage(LogLevel lev,std::string_view msg,SourceLocation loc = SourceLocation()):location(loc),message(msg),level(lev){}

    LogMessage(LogMessage const&) = default;
    LogMessage& operator=(LogMessage const&) = default;
    SourceLocation location;
    std::string_view message;
    LogLevel level;

};



}

