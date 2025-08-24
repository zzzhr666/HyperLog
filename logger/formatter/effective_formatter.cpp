
#include "effective_formatter.h"

void logger::EffectiveFormatter::Format(const logger::LogMessage& log_msg, logger::MemoryBuffer* dest_buffer) {
    EffectiveMsg msg;
    msg.set_level(static_cast<int>(log_msg.level));
    msg.set_timestamp(std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count());
    msg.set_pid(static_cast<int>(GetProcessId()));
    msg.set_tid(static_cast<int>(GetThreadId()));
    msg.set_line(static_cast<int>(log_msg.location.line()));
    msg.set_file_name(log_msg.location.file_name());
    msg.set_func_name(log_msg.location.function_name());
    msg.set_log_info(log_msg.message);

    size_t size = msg.ByteSizeLong();
    dest_buffer->resize(size);
    if (!msg.SerializeToArray(dest_buffer->data(), static_cast<int>(size))) {
        LOG_ERROR("Serialization failed!");
    }
}
