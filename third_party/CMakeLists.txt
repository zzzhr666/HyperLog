cmake_minimum_required(VERSION 3.22)

set(THIRD_PARTY_DIR ${CMAKE_CURRENT_SOURCE_DIR})

set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries" FORCE)

add_library(fmt INTERFACE)
target_include_directories(fmt INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/fmt/include)
target_compile_definitions(fmt INTERFACE FMT_HEADER_ONLY)


add_subdirectory(${THIRD_PARTY_DIR}/gtest)
add_subdirectory(zlib)
add_subdirectory(zstd/build/cmake)

set(CRYPTOPP_BUILD_TESTING OFF CACHE BOOL "Disable Crypto++ tests" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Force Crypto++ as static" FORCE)
set(CRYPTOPP_SOURCES "${THIRD_PARTY_DIR}/cryptopp/cryptopp" CACHE PATH "" FORCE)
add_subdirectory(cryptopp)

