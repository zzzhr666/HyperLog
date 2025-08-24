#pragma once

#include <chrono>
#include "formatter.h"
#include "internal_log.h"
#include "utils/system_utils.h"
#include "protobuf/effective_message.pb.h"

namespace logger{
    class EffectiveFormatter:public Formatter{
    public:
        EffectiveFormatter() =default;
        ~EffectiveFormatter() override = default;
        void Format(const logger::LogMessage &log_msg, logger::MemoryBuffer *dest_buffer) override;
    };

}
