cmake_minimum_required(VERSION 3.22)

set(THIRD_PARTY_DIR ${CMAKE_CURRENT_SOURCE_DIR})

set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries" FORCE)

add_library(fmt INTERFACE)
target_include_directories(fmt INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/fmt/include)
target_compile_definitions(fmt INTERFACE FMT_HEADER_ONLY)


add_subdirectory(${THIRD_PARTY_DIR}/gtest)
add_subdirectory(zlib)
add_subdirectory(zstd/build/cmake)

