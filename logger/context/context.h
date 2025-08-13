#pragma once
#include <memory>

#include "executor.h"

namespace logger::context {
class ExecutorManager;

class Context {
public:
    static Context* GetInstance() {
        static Context instance;
        return &instance;
    }

    Executor* GetExecutor();

    TaskRunnerTag NewTaskRunner(TaskRunnerTag tag);

    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;
    ~Context();



private:
    Context();

private:
    std::unique_ptr<ExecutorManager> executor_manager_;
};

}

#define CONTEXT logger::context::Context::GetInstance()
#define EXECUTOR CONTEXT->GetExecutor()
#define NEW_TASK_RUNNER(tag) CONTEXT->NewTaskRunner(tag)
#define POST_TASK(runner_tag, task) EXECUTOR->PostTask(runner_tag, task)
#define WAIT_TASK_IDLE(runner_tag) EXECUTOR->PostTask(runner_tag, []{}).wait()
#define POST_REPEATED_TASK(runner_tag, task, t, repeat_num) EXECUTOR->PostRepeatTask(runner_tag, task, t, repeat_num)
