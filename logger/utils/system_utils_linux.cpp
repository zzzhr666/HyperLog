
#include "system_utils.h"
#include <unistd.h>

size_t logger::GetPageSize() {
    return getpagesize();
}

size_t logger::GetProcessId() {
    return static_cast<size_t>(getpid());
}

size_t logger::GetThreadId() {
    return static_cast<size_t>(gettid());
}

void logger::LocalTime(std::tm* tm, std::time_t* now) {
    localtime_r(now,tm);
}
