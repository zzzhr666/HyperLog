
#pragma once

#include <memory>
#include "variadic_log_handle.h"

namespace logger {

    class LogFactory {
        static LogFactory& GetInstance();

        VariadicLogHandle* GetLogHandle();

        void SetLogHandle(std::shared_ptr<VariadicLogHandle> log_handle);

    private:
        LogFactory() = default;

    private:
        std::shared_ptr<VariadicLogHandle> log_handle_;

    };

} // logger