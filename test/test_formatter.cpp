#include <gtest/gtest.h>
#include "formatter/default_formatter.h"

using namespace logger;

class DefaultFormatterTest : public testing::Test {
protected:
    LogMessage msg_ = LogMessage(LogLevel::kInfo, "test formatter.");
    DefaultFormatter formatter_;
};


TEST_F(DefaultFormatterTest, DefaultFormat) {
    std::string s;
    formatter_.Format(msg_,&s);
    std::cout << s;
}