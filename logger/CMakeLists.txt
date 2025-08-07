# 防止重复 include
include_guard(GLOBAL)

# 当前 logger 模块的源文件设置
if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(MMAP_SRCS mmap/mmap_aux.cpp mmap/mmap_linux.cpp)
    set(UTIL_SRCS utils/system_utils_linux.cpp utils/file_utils.cpp utils/system_utils_linux.cpp)
    list(APPEND LIBS pthread)  # Linux 平台下添加 pthread
elseif (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(MMAP_SRCS mmap/mmap_aux.cpp mmap/mmap_win.cpp)
    set(UTIL_SRCS utils/file_utils.cpp utils/system_utils_win.cpp)
    list(APPEND LIBS Kernel32)  # Windows 下常用库
else ()
    message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}")
endif ()

# 所有源文件集合
set(SRCS
        ${MMAP_SRCS}
        ${UTIL_SRCS}
)

# 打印一下当前链接库信息，调试用
message(STATUS "logger LIBS=${LIBS}")

# 添加静态库目标
add_library(logger STATIC ${SRCS})

# 设置 C++20 和其他编译设置
target_compile_features(logger PUBLIC cxx_std_20)

# 设置头文件路径（推荐写法）
target_include_directories(logger
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}     # logger/
        ${CMAKE_CURRENT_SOURCE_DIR}/..  # 项目根目录
)

# 设置平台相关的库链接
target_link_libraries(logger PRIVATE ${LIBS})

# 可选：设置预处理宏（如果有 ENABLE_LOG 等）
target_compile_definitions(logger PRIVATE ENABLE_LOG=1)
