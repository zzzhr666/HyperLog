# 生成静态库
add_library(decoder STATIC
        decoder.cpp
        decode_formatter.cpp
        base_formatter.cpp
        formatter_factory.cpp
)

target_include_directories(decoder PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(decoder PUBLIC logger pthread)
