#pragma once

#include <chrono>
#include <string_view>


namespace logger {
class Timer {
public:
    explicit Timer(std::string_view info):info_(info),start_(std::chrono::steady_clock::now()) {
    }
    ~Timer() {
        auto diff = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start_);
        //todo
    }

private:
    std::string_view info_;
    std::chrono::time_point<std::chrono::steady_clock> start_;
};
}