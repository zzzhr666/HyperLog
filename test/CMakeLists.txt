enable_testing()

add_executable(mmap_test
        test_mmap.cpp
)

target_include_directories(mmap_test PRIVATE
        ${PROJECT_SOURCE_DIR}/logger
)

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

target_link_libraries(mmap_test
        GTest::gtest
        GTest::gtest_main
        Threads::Threads
        logger
)

add_test(NAME mmap_test COMMAND mmap_test)
