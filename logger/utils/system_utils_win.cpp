#include "system_utils.h"
#include <windows.h>

[[nodiscard]]size_t logger::GetPageSize() {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwPageSize;
}

[[nodiscard]]size_t logger::GetProcessId() {
    return static_cast<size_t>(::GetCurrentProcessId());
}

[[nodiscard]]size_t logger::GetThreadId() {
    return static_cast<size_t>(::GetCurrentThreadId());
}

void logger::LocalTime(std::tm* tm, std::time_t* now) {
    if (tm && now) {
        localtime_s(tm, now);
    }

}
