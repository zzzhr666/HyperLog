#include "threadpool.h"

#include <iostream>

#include "fmt/core.h"

bool logger::context::ThreadPool::Start() {
    if (available_.load(std::memory_order_acquire)) {
        return false;
    }

    shutdown_.store(false, std::memory_order_release);
    available_.store(true, std::memory_order_release);

    for (uint32_t i = 0; i < worker_count; ++i) {
        threads_.emplace_back([this] {
            while (true) {
                Task task;
                {
                    std::unique_lock<std::mutex> lock(task_mutex_);
                    cv_.wait(lock, [this] {
                        return shutdown_.load(std::memory_order_acquire) || !task_queue_.empty();
                    });

                    if (shutdown_.load(std::memory_order_acquire) && task_queue_.empty()) {
                        break;
                    }

                    task = std::move(task_queue_.front());
                    task_queue_.pop();
                }
                try {
                    task();
                }catch (std::exception& e) {
                    std::cerr << "Exception in task: " << e.what() << std::endl;
                }
            }
        });
    }
    return true;
}

void logger::context::ThreadPool::Stop() {
    if (shutdown_.load(std::memory_order_acquire)) {
        return;
    }
    shutdown_.store(true, std::memory_order_release);
    available_.store(false, std::memory_order_release);

    cv_.notify_all();

    for (auto& thread : threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    threads_.clear();
}