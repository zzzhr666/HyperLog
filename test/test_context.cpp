// test_executor.cpp

#include <gtest/gtest.h>
#include <atomic>
#include <chrono>
#include <thread>

#include "context/context.h"
#include "context/executor.h"
#include "context/executor.h"

using namespace logger::context;

class ExecutorAdvancedTest : public ::testing::Test {
protected:
    Executor executor_;
    TaskRunnerTag runner_tag_;

    void SetUp() override {
        runner_tag_ = executor_.AddTaskRunner(1);
    }
};

// 测试复杂任务：带参数，返回值的任务投递
TEST_F(ExecutorAdvancedTest, PostTaskWithReturnValue) {
    auto fut = executor_.PostTask(runner_tag_, [](int a, int b) {
        return a + b;
    }, 10, 20);

    EXPECT_EQ(fut.get(), 30);
}

// 测试多个任务并发投递，验证执行顺序及结果
TEST_F(ExecutorAdvancedTest, MultipleConcurrentTasks) {
    std::vector<std::future<int>> futures;
    for (int i = 0; i < 10; ++i) {
        futures.push_back(executor_.PostTask(runner_tag_, [i] {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            return i * i;
        }));
    }

    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(futures[i].get(), i * i);
    }
}

// 测试重复任务，累加计数，确认执行次数与预期一致
TEST_F(ExecutorAdvancedTest, RepeatedTaskCounter) {
    std::atomic<int> counter{0};
    RepeatTaskId id = executor_.PostRepeatTask(runner_tag_, [&counter] {
        ++counter;
    }, std::chrono::milliseconds(20), 10);

    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    EXPECT_EQ(counter.load(), 10);

    executor_.CancelRepeatTask(id);
}

// 测试宏的正确使用：投递任务，等待空闲，重复任务
TEST_F(ExecutorAdvancedTest, MacrosUsageTest) {
    TaskRunnerTag tag = NEW_TASK_RUNNER(2);

    std::atomic<int> counter{0};

    // 使用宏POST_TASK投递任务
    auto fut = POST_TASK(tag, [&counter]() {
                         counter += 5;
                         return counter.load();
                         });

    EXPECT_EQ(fut.get(), 5);

    // 投递一个空任务，等待任务队列空闲
    WAIT_TASK_IDLE(tag);

    // 使用宏POST_REPEATED_TASK投递重复任务
    RepeatTaskId rep_id = POST_REPEATED_TASK(tag, [&counter] {
                                             ++counter;
                                             }, std::chrono::milliseconds(10), 5);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    EXPECT_GE(counter.load(), 10); // 5 + 5次递增

    executor_.CancelRepeatTask(rep_id);
}

// 测试延迟任务和重复任务混合
TEST_F(ExecutorAdvancedTest, DelayAndRepeatedTasksMix) {
    std::atomic<int> delayed_counter{0};
    std::atomic<int> repeated_counter{0};

    executor_.PostDelayTask(runner_tag_, [&delayed_counter] {
        delayed_counter = 100;
    }, std::chrono::milliseconds(50));

    RepeatTaskId rep_id = executor_.PostRepeatTask(runner_tag_, [&repeated_counter]() {
        ++repeated_counter;
    }, std::chrono::milliseconds(20), 3);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    EXPECT_EQ(delayed_counter.load(), 100);
    EXPECT_EQ(repeated_counter.load(), 3);

    executor_.CancelRepeatTask(rep_id);
}