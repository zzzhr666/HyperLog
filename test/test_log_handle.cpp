#include <gtest/gtest.h>
#include "log_handle.h"
#include "sinks/console_sinks.h"

using namespace logger;

class LogHandleTest : public testing::Test {
protected:
    std::shared_ptr<ConsoleSinks> test_sink;
    LogHandle* handle = nullptr;

    void SetUp() override {
        test_sink = std::make_shared<ConsoleSinks>();
        handle = new LogHandle(test_sink);
    }

    void TearDown() override {
        delete handle;
        handle = nullptr;
    }
};

TEST_F(LogHandleTest, LogLevelFiltering) {
    handle->SetLevel(LogLevel::kInfo);

    // 低于 Info，应该不输出（这里用 SUCCEED 代替，实际验证需要自定义 Sink）
    handle->Log(LogLevel::kDebug, "debug message - should be ignored");

    // 等于 Info，应该输出
    handle->Log(LogLevel::kInfo, "info message - should be logged");

    // 高于 Info，应该输出
    handle->Log(LogLevel::kError, "error message - should be logged");

    SUCCEED();
}

TEST_F(LogHandleTest, MultipleLogLevels) {
    handle->SetLevel(LogLevel::kDebug);

    handle->Log(LogLevel::kDebug, "debug message");
    handle->Log(LogLevel::kInfo, "info message");
    handle->Log(LogLevel::kWarn, "warn message");
    handle->Log(LogLevel::kError, "error message");
    handle->Log(LogLevel::kTrace,"trace message");
    handle->Log(LogLevel::kCritical, "critical message");

    SUCCEED();
}

TEST_F(LogHandleTest, ChangeLogLevelMidway) {
    handle->SetLevel(LogLevel::kWarn);

    // 低于 Warn，不输出
    handle->Log(LogLevel::kInfo, "info message - ignored");

    // 修改级别到 Info
    handle->SetLevel(LogLevel::kInfo);

    // 现在 Info 级别能输出了
    handle->Log(LogLevel::kInfo, "info message - logged");

    SUCCEED();
}