enable_testing()

add_executable(mmap_test
        test_mmap.cpp
        test_space.cpp
        test_formatter.cpp
        test_sinks.cpp
        test_log_handle.cpp
        test_threadpool.cpp
)

target_include_directories(mmap_test PRIVATE
        ${PROJECT_SOURCE_DIR}/logger
)

target_link_libraries(mmap_test PRIVATE gtest gtest_main logger Threads::Threads)

add_test(NAME mmap_test COMMAND mmap_test)
