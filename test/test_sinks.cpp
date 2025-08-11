#include <gtest/gtest.h>

#include"sinks/console_sinks.h"

using namespace logger;

class ConsoleSinksTest : public testing::Test {
protected:
    ConsoleSinks console_sinks_;
};



TEST_F(ConsoleSinksTest,ConsoleSinksLog) {
    console_sinks_.Log(LogMessage(LogLevel::kCritical,"critical message test."));
}


