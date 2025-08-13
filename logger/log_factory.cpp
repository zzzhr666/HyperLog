
#include "log_factory.h"

logger::LogFactory& logger::LogFactory::GetInstance() {
    static LogFactory instance;
    return instance;
}

logger::VariadicLogHandle* logger::LogFactory::GetLogHandle() {
    return log_handle_.get();
}

void logger::LogFactory::SetLogHandle(std::shared_ptr<VariadicLogHandle> log_handle) {
    log_handle_ = log_handle;
}
