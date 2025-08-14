#include <gtest/gtest.h>

#include "internal_log.h"


class TestInternalLog:public testing::Test {
protected:

};


TEST_F(TestInternalLog,TestMacro) {
    auto name = "Mike";
    int age = 10;
    LOG_INFO("INFO message!");
    LOG_DEBUG("my name is {}",name);
    LOG_ERROR("my name is {},and i am {} years old.",name,age);
}