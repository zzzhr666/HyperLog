enable_testing()

add_executable(mmap_test
#        test_mmap.cpp
#        test_space.cpp
#        test_formatter.cpp
#        test_sinks.cpp
#        test_log_handle.cpp
#        test_threadpool.cpp
#        test_internal_log.cpp
#        test_context.cpp
#        test_compress.cpp
#        test_crypto.cpp
        test_protobuf.cpp
)

target_include_directories(mmap_test PRIVATE
        ${PROJECT_SOURCE_DIR}/logger
)

target_link_libraries(mmap_test PRIVATE gtest gtest_main logger Threads::Threads zlib libzstd_shared protobuf::libprotobuf
        protobuf::libprotobuf-lite
)
target_compile_definitions(mmap_test PRIVATE INTERNAL_LOG=true)

add_test(NAME mmap_test COMMAND mmap_test)
