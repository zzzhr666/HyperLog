#include <functional>
#include <utility>

namespace logger {
    class ExecuteInTheEnd {
    public:
        ExecuteInTheEnd() = default;

        ExecuteInTheEnd(ExecuteInTheEnd const&) = delete;
        ExecuteInTheEnd& operator=(ExecuteInTheEnd const&) = delete;

        ExecuteInTheEnd(ExecuteInTheEnd&&) = default;
        ExecuteInTheEnd& operator=(ExecuteInTheEnd&&) = default;

        ~ExecuteInTheEnd(){
            if (function_){
                function_();
            }
        }

        template<typename F,typename... Args>
        explicit ExecuteInTheEnd(F&& f, Args&&... args){
            function_ = std::bind(std::forward<F>(f),std::forward<Args>(args)...);
        }


    private:
        std::function<void()> function_;
    };
}

#define LOG_CONCAT(a,b) a##b
#define MAKE_DEFER(line) logger::ExecuteInTheEnd LOG_CONCAT(defer,line)
#undef LOG_DEFER
#define LOG_DEFER(callable_func) MAKE_DEFER(__LINE__)(callable_func);