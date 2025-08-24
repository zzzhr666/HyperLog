cmake_minimum_required(VERSION 3.22)
project(HyperLog VERSION 1.1.1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 编译器相关选项
if(MSVC)
    add_compile_options(/MP /source-charset:utf-8 /execution-charset:utf-8)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Zi")
    set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /Zi")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /DEBUG /OPT:REF /OPT:ICF")
else()
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# 根据构建类型添加宏
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DEBUG)
else()
    add_compile_definitions(NDEBUG)
endif()

# 找线程库
find_package(Threads REQUIRED)

# 子目录
add_subdirectory(third_party)
add_subdirectory(logger)
add_subdirectory(decode)
#add_subdirectory(test)
add_subdirectory(example)
