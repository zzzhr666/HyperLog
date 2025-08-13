#pragma once
#include <atomic>
#include <vector>
#include <queue>
#include <functional>
#include <condition_variable>
#include <future>
#include <mutex>
#include <thread>

#include "internal_log.h"

namespace logger::context {

class ThreadPool {
public:
    explicit ThreadPool(uint32_t worker_num)
        : shutdown_(true), available_(false), worker_count(worker_num) {}

    ~ThreadPool() {
        Stop();
    }

    // 禁止拷贝和赋值
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    bool Start();
    void Stop();


    template<typename F, typename... Args>
    auto RunTask(F&& f, Args&&... args) -> std::future<std::invoke_result_t<F, Args...>> {
        using return_type = std::invoke_result_t<F, Args...>;

        if (!available_.load() || shutdown_.load()) {
            throw std::runtime_error("ThreadPool not running or is shutdown");
        }

        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...));

        std::future<return_type> res = task->get_future();

        {
            std::lock_guard<std::mutex> lock(task_mutex_);
            task_queue_.emplace([task]() { (*task)(); });
        }
        cv_.notify_one();

        return res;
    }

private:
    using Task = std::function<void()>;

    std::atomic<bool> shutdown_;
    std::atomic<bool> available_;

    std::queue<Task> task_queue_;
    std::mutex task_mutex_;
    std::condition_variable cv_;

    uint32_t worker_count;
    std::vector<std::thread> threads_;
};

}
