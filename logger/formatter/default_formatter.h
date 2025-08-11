#pragma once

#include <chrono>

#include "formatter.h"
#include"fmt/chrono.h"
#include "utils/system_utils.h"

namespace logger {

class DefaultFormatter :public Formatter{
public:
    void Format(LogMessage const& log_msg, MemoryBuffer* dest_buffer) override;
};
}