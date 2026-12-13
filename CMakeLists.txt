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
    add_executable(sec2_tests tests/libraries_test.cpp)
    target_link_libraries(sec2_tests PRIVATE sec2_core)

    if(MSVC)
        target_compile_options(sec2_tests PRIVATE /UNDEBUG)
    else()
        target_compile_options(sec2_tests PRIVATE -UNDEBUG)
    endif()
    add_test(NAME sec2_tests COMMAND sec2_tests)
endif()
