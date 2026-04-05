cmake_minimum_required(VERSION 3.20)
project(VeloVoiceTTS VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT WIN32)
    message(FATAL_ERROR "This project targets Windows only (SAPI5)")
endif()

option(BUILD_TESTS "Build test suite" ON)
option(BUILD_TOOLS "Build diagnostic tools" ON)

add_subdirectory(src)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_TOOLS)
    add_subdirectory(tools)
endif()
