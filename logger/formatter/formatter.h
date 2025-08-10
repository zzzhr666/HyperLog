#pragma once

#include "log_defs.h"
#include "log_msg.h"
namespace logger {

class Formatter {
public:
    virtual ~Formatter() = default;

    virtual void Format(LogMessage const& log_msg,MemoryBuffer* dest_buffer) = 0;
};

}