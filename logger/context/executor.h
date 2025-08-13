#pragma once

#include <functional>
#include <chrono>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <unordered_set>
#include <memory>
#include <utility>

#include "threadpool.h"

namespace logger::context {
using Task = std::function<void()>; // 任务类型，封装任意可调用对象
using TaskRunnerTag = uint64_t; // 任务执行器标识符，用于区分不同任务执行队列
using RepeatTaskId = uint64_t; // 重复任务的唯一标识符

class Executor {
private:
    // 定时任务管理器，支持延迟任务与重复任务调度
    class ExecutorTimer {
    public:
        // 定时任务项，包含执行时间点、任务和重复任务ID
        struct TaskItem {
            std::chrono::time_point<std::chrono::high_resolution_clock> time_point; // 任务计划执行时间
            Task task; // 待执行的任务函数
            RepeatTaskId id; // 重复任务ID，标识重复任务

            // 优先队列排序规则，时间点越早优先级越高
            bool operator<(TaskItem const& b) const {
                return time_point > b.time_point;
            }

            // 构造函数，初始化任务时间和函数，重复任务ID默认为0
            TaskItem(std::chrono::time_point<std::chrono::high_resolution_clock> tp, Task t)
                : time_point(tp), task(std::move(t)), id(0) {
            }

            TaskItem(std::chrono::time_point<std::chrono::high_resolution_clock> tp, Task t, RepeatTaskId id0)
                : time_point(tp), task(std::move(t)), id(id0) {
            }
        };

        ExecutorTimer();
        ~ExecutorTimer();

        ExecutorTimer(ExecutorTimer const&) = delete;
        ExecutorTimer& operator=(ExecutorTimer const&) = delete;

        bool Start(); // 启动定时任务调度线程
        void Stop(); // 停止调度线程

        void PostDelayTask(Task task, std::chrono::microseconds const& t); // 提交延迟执行任务
        RepeatTaskId PostRepeatTask(Task task, std::chrono::microseconds const& t, uint64_t repeat_num); // 提交重复执行任务
        void CancelRepeatTask(RepeatTaskId id); // 取消重复任务

    private:
        void Run_(); // 调度线程主循环，执行定时任务
        void PostRepeatTask_(Task task, std::chrono::microseconds const& t, RepeatTaskId id, uint64_t repeat_num);
        // 内部重复任务处理
        RepeatTaskId GetNextRepeatId(); // 获取新的重复任务ID

    private:
        std::priority_queue<TaskItem> task_queue_; // 定时任务优先队列，按时间排序
        std::mutex mutex_;
        std::condition_variable cv_;

        std::atomic<bool> running_; // 调度线程运行标志
        std::unique_ptr<ThreadPool> thread_pool_; // 任务线程池，用于执行定时任务

        std::atomic<RepeatTaskId> repeat_task_id_; // 重复任务ID生成器
        std::unordered_set<RepeatTaskId> repeat_task_set_; // 当前活跃的重复任务ID集合
        std::mutex set_mutex_;
    };

    // 任务执行上下文，管理多个任务执行器（线程池）
    class ExecutorContext {
    public:
        ExecutorContext() = default;
        ~ExecutorContext() = default;

        ExecutorContext(ExecutorContext const&) = delete;
        ExecutorContext& operator=(ExecutorContext const&) = delete;

        TaskRunnerTag AddTaskRunner(TaskRunnerTag const& tag); // 添加新的任务执行器，返回其标识

    private:
        using TaskRunner = ThreadPool;
        using TaskRunnerPtr = std::unique_ptr<TaskRunner>;
        friend class Executor;

        TaskRunner* GetTaskRunner_(TaskRunnerTag const& tag); // 根据tag获取对应任务执行器指针
        static TaskRunnerTag GetNextRunnerTag_(); // 生成新的任务执行器tag

    private:
        std::mutex mutex_;
        std::unordered_map<TaskRunnerTag, TaskRunnerPtr> tag_to_ptr_; // tag到任务执行器的映射
    };

private:
    std::unique_ptr<ExecutorTimer> timer_; // 定时任务管理器
    std::unique_ptr<ExecutorContext> context_; // 任务执行上下文

public:
    Executor();
    ~Executor();

    Executor(Executor const&) = delete;
    Executor& operator=(Executor const&) = delete;

    TaskRunnerTag AddTaskRunner(TaskRunnerTag const& tag); // 添加任务执行器接口

    // 延迟执行任务，t为延迟时间
    template <typename Rep, typename Period>
    void PostDelayTask(TaskRunnerTag const& tag, Task task, std::chrono::duration<Rep, Period> const& t) {
        Task todo_function = [this,task = std::move(task),tag] {
            PostTask(tag, task);
        };
        timer_->Start();
        timer_->PostDelayTask(todo_function, std::chrono::duration_cast<std::chrono::microseconds>(t));
    }

    // 重复执行任务，t为间隔时间，repeat_num为执行次数
    template <typename Rep, typename Period>
    RepeatTaskId PostRepeatTask(TaskRunnerTag const& tag, Task task, std::chrono::duration<Rep, Period> const& t,
                                uint64_t repeat_num) {
        Task todo_function = [this,tag,task = std::move(task)] {
            PostTask(tag, task);
        };

        timer_->Start();
        return timer_->PostRepeatTask(todo_function, std::chrono::duration_cast<std::chrono::microseconds>(t),
                                      repeat_num);
    }

    void CancelRepeatTask(TaskRunnerTag const& tag); // 取消重复任务接口

    // 通用任务投递接口，支持任意可调用对象和参数，返回对应future
    template <typename F, typename... Args>
    auto PostTask(TaskRunnerTag const& tag, F&& f, Args&&... args) -> std::future<std::invoke_result_t<F, Args...>> {
        ExecutorContext::TaskRunner* runner = context_->GetTaskRunner_(tag);
        return runner->RunTask(std::forward<F>(f), std::forward<Args>(args)...);
    }
};
}