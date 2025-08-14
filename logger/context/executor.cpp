#include "executor.h"

#include <utility>

// 构造，创建单线程线程池，初始化状态
logger::context::Executor::ExecutorTimer::ExecutorTimer() {
    thread_pool_ = std::make_unique<ThreadPool>(1);
    repeat_task_id_.store(1, std::memory_order_release);
    running_.store(false, std::memory_order_release);
}

// 析构，调用停止函数释放资源
logger::context::Executor::ExecutorTimer::~ExecutorTimer() {
    Stop();
}

// 停止定时器，设置状态，通知等待线程，释放线程池
void logger::context::Executor::ExecutorTimer::Stop() {
    running_.store(false, std::memory_order_release);
    cv_.notify_all();
    thread_pool_.reset();
}

bool logger::context::Executor::ExecutorTimer::Start() {
    // 如果已经运行，直接返回true
    if (running_.load(std::memory_order_acquire)) {
        return true;
    }
    // 设置运行标志为true
    running_.store(true, std::memory_order_release);

    // 启动线程池
    auto ret = thread_pool_->Start();

    // 在线程池中运行定时器线程函数
    thread_pool_->RunTask([this] {
        Run_();
    });

    return ret;
}

void logger::context::Executor::ExecutorTimer::Run_() {
    while (running_.load(std::memory_order_acquire)) {
        std::unique_lock<std::mutex> lock(mutex_);
        // 等待线程停止或任务队列非空
        cv_.wait(lock, [this] {
            return !running_.load(std::memory_order_acquire) || !task_queue_.empty();
        });

        if (!running_.load(std::memory_order_acquire)) {
            break;
        }

        // 获取最早的任务
        auto task_item = task_queue_.top();

        if (std::lock_guard<std::mutex> set_lock(set_mutex_);
            task_item.id != 0 && !repeat_task_set_.contains(task_item.id)) {
            task_queue_.pop();
            continue;
        }

        // 计算任务时间差
        auto diff = std::chrono::duration_cast<std::chrono::microseconds>(
            task_item.time_point - std::chrono::high_resolution_clock::now()
            );

        if (diff.count() > 0) {
            // 任务时间未到，等待剩余时间
            cv_.wait_until(lock, task_item.time_point, [this,&task_item] {
                return !running_.load(std::memory_order_acquire) || (
                           !task_queue_.empty() && task_queue_.top().time_point < task_item.time_point);
            });
            continue;
        }
        // 时间到了，弹出任务并执行
        task_queue_.pop();
        lock.unlock();
        task_item.task();
    }
}

void logger::context::Executor::ExecutorTimer::PostDelayTask(Task task, const std::chrono::microseconds& t) {
    TaskItem task_item(std::chrono::high_resolution_clock::now() + t, std::move(task));
    {
        std::unique_lock<std::mutex> lock(mutex_);
        task_queue_.emplace(std::move(task_item));
    }
    cv_.notify_one();
}

logger::context::RepeatTaskId logger::context::Executor::ExecutorTimer::GetNextRepeatId() {
    return repeat_task_id_.fetch_add(1, std::memory_order_relaxed);
}

logger::context::RepeatTaskId
logger::context::Executor::ExecutorTimer::PostRepeatTask(Task task, const std::chrono::microseconds& t,
                                                         uint64_t repeat_num) {
    RepeatTaskId id = GetNextRepeatId();
    {
        std::lock_guard<std::mutex> lock(set_mutex_);
        repeat_task_set_.insert(id);
    }
    PostRepeatTask_(std::move(task), t, id, repeat_num);
    return id;
}

void logger::context::Executor::ExecutorTimer::PostRepeatTask_(Task task, const std::chrono::microseconds& t,
                                                               RepeatTaskId id, uint64_t repeat_num) {
    {
        std::lock_guard<std::mutex> lock(set_mutex_);
        //若id不存在，则代表该任务已经被取消
        if (!repeat_task_set_.contains(id)) {
            return;
        }

        //若执行完毕则清理set中的id
        if (repeat_num == 0) {
            repeat_task_set_.erase(id);
            return;
        }
    }

    task();

    Task next_func = [this,task = std::move(task), t, id, repeat_num]() mutable {
        PostRepeatTask_(std::move(task), t, id, repeat_num - 1);
    };

    TaskItem task_item(std::chrono::high_resolution_clock::now() + t, next_func, id);
    {
        std::unique_lock<std::mutex> lock(mutex_);
        task_queue_.emplace(std::move(task_item));
    }
    cv_.notify_one();
}


void logger::context::Executor::ExecutorTimer::CancelRepeatTask(RepeatTaskId id) {
    std::lock_guard<std::mutex> lock(set_mutex_);
    repeat_task_set_.erase(id);
}


logger::context::TaskRunnerTag logger::context::Executor::ExecutorContext::AddTaskRunner(
    TaskRunnerTag const& tag) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto cur_tag = tag;
    while (tag_to_ptr_.contains(cur_tag)) {
        cur_tag = GetNextRunnerTag_();
    }

    TaskRunnerPtr runner_ptr = std::make_unique<ThreadPool>(1);
    runner_ptr->Start();
    tag_to_ptr_.emplace(cur_tag, std::move(runner_ptr));
    return cur_tag;
}

logger::context::TaskRunnerTag logger::context::Executor::ExecutorContext::GetNextRunnerTag_() {
    static TaskRunnerTag i = 0;
    return i++;
}

logger::context::Executor::ExecutorContext::TaskRunner* logger::context::Executor::ExecutorContext::GetTaskRunner_(
    TaskRunnerTag const& tag) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (tag_to_ptr_.contains(tag)) {
        return tag_to_ptr_[tag].get();
    }

    return nullptr;
}

logger::context::Executor::Executor() {
    timer_ = std::make_unique<ExecutorTimer>();
    context_ = std::make_unique<ExecutorContext>();
}

logger::context::Executor::~Executor() {
    timer_.reset();
    context_.reset();
}

logger::context::TaskRunnerTag logger::context::Executor::AddTaskRunner(TaskRunnerTag const& tag) {
    return context_->AddTaskRunner(tag);
}


void logger::context::Executor::CancelRepeatTask(TaskRunnerTag const& tag) {
    timer_->CancelRepeatTask(tag);
}