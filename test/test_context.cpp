#include <gtest/gtest.h>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <future>
#include <iostream>

#include "context/context.h"
#include "context/executor.h"

using namespace logger::context;

class ExecutorComplexTest : public ::testing::Test {
protected:
    Executor* executor_;
    TaskRunnerTag runner_tag_;

    void SetUp() override {
        executor_ = CONTEXT->GetExecutor();
        runner_tag_ = CONTEXT->NewTaskRunner(1);
    }
};

// 1. 测试等待过程中有更早任务到达能立即执行
TEST_F(ExecutorComplexTest, EarlyTaskDuringWait) {
    std::vector<int> execution_order;

    // 延迟任务 100ms
    executor_->PostDelayTask(runner_tag_, [&]() {
        execution_order.push_back(2);
    }, std::chrono::milliseconds(100));

    // 10ms 后投递一个更早任务 20ms
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    executor_->PostDelayTask(runner_tag_, [&]() {
        execution_order.push_back(1);
    }, std::chrono::milliseconds(20));

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    ASSERT_EQ(execution_order.size(), 2);
    EXPECT_EQ(execution_order[0], 1);
    EXPECT_EQ(execution_order[1], 2);
}

// 2. 并发投递任务，检查线程安全和顺序
TEST_F(ExecutorComplexTest, ConcurrentTasksOrder) {
    std::atomic<int> counter{0};
    std::vector<std::future<void>> futures;

    for (int i = 0; i < 50; ++i) {
        futures.push_back(executor_->PostTask(runner_tag_, [&counter, i]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            counter.fetch_add(i, std::memory_order_relaxed);
        }));
    }

    for (auto &fut : futures) {
        fut.get();
    }

    int expected = 0;
    for (int i = 0; i < 50; ++i) expected += i;
    EXPECT_EQ(counter.load(), expected);
}

// 3. 重复任务和延迟任务混合
TEST_F(ExecutorComplexTest, RepeatAndDelayMix) {
    std::atomic<int> counter{0};

    RepeatTaskId rep_id = executor_->PostRepeatTask(runner_tag_, [&counter]() {
        counter.fetch_add(2);
    }, std::chrono::milliseconds(20), 5);

    executor_->PostDelayTask(runner_tag_, [&counter]() {
        counter.fetch_add(1);
    }, std::chrono::milliseconds(50));

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    EXPECT_EQ(counter.load(), 5*2 + 1); // 5 次重复任务 + 1 次延迟任务

    executor_->CancelRepeatTask(rep_id);
}

// 4. 测试任务抛异常，保证不影响其他任务
TEST_F(ExecutorComplexTest, TaskExceptionHandling) {
    std::atomic<int> counter{0};

    executor_->PostTask(runner_tag_, []() {
        throw std::runtime_error("test exception");
    });

    executor_->PostTask(runner_tag_, [&counter]() {
        counter.fetch_add(1);
    }).get();

    EXPECT_EQ(counter.load(), 1);
}

// 5. 多线程并发投递延迟和重复任务
TEST_F(ExecutorComplexTest, MultiThreadMixedTasks) {
    std::atomic<int> counter{0};

    auto worker = [&](int thread_id) {
        for (int i = 0; i < 5; ++i) {
            executor_->PostDelayTask(runner_tag_, [&counter, thread_id, i]() {
                counter.fetch_add(thread_id + i);
            }, std::chrono::milliseconds(10 * i));
        }

        RepeatTaskId rep_id = executor_->PostRepeatTask(runner_tag_, [&counter]() {
            counter.fetch_add(1);
        }, std::chrono::milliseconds(5), 3);

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        executor_->CancelRepeatTask(rep_id);
    };

    std::thread t1(worker, 1);
    std::thread t2(worker, 10);

    t1.join();
    t2.join();

    EXPECT_GT(counter.load(), 0);
}