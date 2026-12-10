cmake_minimum_required(VERSION 3.24)
project(sec2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sec2_core src/libraries.cpp)
target_include_directories(sec2_core PUBLIC include)

add_executable(sec2 src/main.cpp)
target_link_libraries(sec2 PRIVATE sec2_core)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.15.2
            URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(sec2_tests tests/libraries_test.cpp)
    target_link_libraries(sec2_tests PRIVATE sec2_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(sec2_tests)
endif()
