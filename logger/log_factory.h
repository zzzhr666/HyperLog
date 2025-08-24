
#pragma once

#include <memory>
#include "variadic_log_handle.h"

namespace logger {

    class LogFactory {
    public:
        static LogFactory& GetInstance();

        [[nodiscard]] VariadicLogHandle* GetLogHandle() const;

        void SetLogHandle(const std::shared_ptr<VariadicLogHandle>& log_handle);

    private:
        LogFactory() = default;

    private:
        std::shared_ptr<VariadicLogHandle> log_handle_;

    };

} // logger