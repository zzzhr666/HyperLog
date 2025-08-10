#pragma once
#include "sinks.h"


namespace logger {
class ConsoleSinks : public LogSink {
public:
    ConsoleSinks();

    ~ConsoleSinks() override = default;

    void Log(LogMessage const& msg) override;

    void SetFormatter(std::unique_ptr<Formatter> formatter) override;

private:
    std::unique_ptr<Formatter> formatter_;
};
}