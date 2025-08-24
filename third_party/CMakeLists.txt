cmake_minimum_required(VERSION 3.22)
project(MyThirdParty)

set(THIRD_PARTY_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# -----------------------------
# fmt
# -----------------------------
add_library(fmt INTERFACE)
target_include_directories(fmt INTERFACE ${THIRD_PARTY_DIR}/fmt/include)
target_compile_definitions(fmt INTERFACE FMT_HEADER_ONLY)

# -----------------------------
# gtest
# -----------------------------
add_subdirectory(${THIRD_PARTY_DIR}/gtest)

# -----------------------------
# zlib (强制静态编译)
# -----------------------------
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Global static build" FORCE)  # 全局静态编译
set(ZLIB_BUILD_SHARED_LIBS OFF CACHE BOOL "Build static zlib" FORCE)
add_subdirectory(${THIRD_PARTY_DIR}/zlib)

# 显式设置zlib变量
set(ZLIB_LIBRARY zlibstatic CACHE INTERNAL "Local zlib static library")
set(ZLIB_INCLUDE_DIR ${THIRD_PARTY_DIR}/zlib CACHE INTERNAL "")
set(ZLIB_FOUND TRUE CACHE INTERNAL "")

# -----------------------------
# zstd
# -----------------------------
add_subdirectory(${THIRD_PARTY_DIR}/zstd/build/cmake)

# -----------------------------
# Protobuf (强制使用本地zlib)
# -----------------------------
# 完全禁用系统zlib查找
set(CMAKE_DISABLE_FIND_PACKAGE_ZLIB TRUE)

# 强制使用静态库
set(Protobuf_USE_STATIC_LIBS ON CACHE BOOL "" FORCE)
set(Protobuf_USE_SYSTEM_ZLIB OFF CACHE BOOL "" FORCE)
set(ZLIB_ROOT ${THIRD_PARTY_DIR}/zlib CACHE PATH "" FORCE)

# 直接覆盖protobuf内部变量
set(protobuf_WITH_ZLIB ON CACHE BOOL "" FORCE)
set(Protobuf_ZLIB_LIBRARY zlibstatic CACHE INTERNAL "")
set(Protobuf_ZLIB_INCLUDE_DIR ${THIRD_PARTY_DIR}/zlib CACHE INTERNAL "")

# 如果系统里有 Abseil
find_package(absl QUIET)
if(absl_FOUND)
    message(STATUS "Found system Abseil at ${absl_DIR}, will use it")
    set(Protobuf_ABSL_PROVIDER "package")
endif()

# 关闭 protobuf 测试
set(protobuf_BUILD_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(${THIRD_PARTY_DIR}/protobuf)

# -----------------------------
# Crypto++
# -----------------------------
set(CRYPTOPP_BUILD_TESTING OFF CACHE BOOL "Disable Crypto++ tests" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Force Crypto++ as static" FORCE)
set(CRYPTOPP_SOURCES "${THIRD_PARTY_DIR}/cryptopp/cryptopp" CACHE PATH "" FORCE)
add_subdirectory(cryptopp)

# 设置RPATH确保运行时正确性
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "\$ORIGIN/../lib")
set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)