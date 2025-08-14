#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <gtest/gtest.h>
#include "context/threadpool.h"

using namespace logger::context;

class TestThreadPool : public testing::Test {
protected:
    ThreadPool thread_pool_{4};  // 4个工作线程

    void SetUp() override {
        std::cout << "=== ThreadPool test starting ===" << std::endl;
        thread_pool_.Start();
    }

    void TearDown() override {
        thread_pool_.Stop();
        std::cout << "=== ThreadPool test finished ===" << std::endl;
    }
};

TEST_F(TestThreadPool, ComplexTasks) {
    std::cout << "Submitting tasks..." << std::endl;

    std::vector<std::future<int>> futures;

    // 提交多个任务
    for (int i = 0; i < 10; ++i) {
        auto fut = thread_pool_.RunTask([i]() {
            std::cout << "Task " << i << " running in thread " << std::this_thread::get_id() << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));  // 模拟耗时
            std::cout << "Task " << i << " done" << std::endl;
            return i * 10;
        });
        futures.push_back(std::move(fut));  // future是不可拷贝的，需要move
    }

    // 提交异常任务
    auto exc_fut = thread_pool_.RunTask([]() -> int {
        std::cout << "Exception task running in thread " << std::this_thread::get_id() << std::endl;
        throw std::runtime_error("Intentional exception");
        return -1;  // 这里其实不会执行
    });

    std::cout << "Waiting for results..." << std::endl;

    // 检查正常任务结果
    for (int i = 0; i < 10; ++i) {
        int val = futures[i].get();
        std::cout << "Result of task " << i << ": " << val << std::endl;
        EXPECT_EQ(val, i * 10);
    }

    // 检测异常任务
    try {
        exc_fut.get();
        FAIL() << "Expected exception not thrown";
    } catch (const std::runtime_error& e) {
        std::cout << "Caught expected exception: " << e.what() << std::endl;
        SUCCEED();
    } catch (...) {
        FAIL() << "Caught unexpected exception";
    }
}
