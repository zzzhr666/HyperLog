enable_testing()

add_executable(mmap_test
        test_mmap.cpp
        test_space.cpp
)

target_include_directories(mmap_test PRIVATE
        ${PROJECT_SOURCE_DIR}/logger
)

if(WIN32)
    target_link_libraries(mmap_test PRIVATE gtest gtest_main logger)
else()
    target_link_libraries(mmap_test PRIVATE GTest::gtest GTest::gtest_main Threads::Threads logger)
endif()

add_test(NAME mmap_test COMMAND mmap_test)
