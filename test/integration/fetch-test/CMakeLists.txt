##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.22)
project(jitsuen-fetch-test LANGUAGES CXX)
enable_testing()

message(STATUS "Testing FetchContent for branch ${GIT_BRANCH}")

# Enable FetchContent
include(FetchContent)

# Retrieve JITSUEN from relative git directory
FetchContent_Declare(jitsuen GIT_REPOSITORY "https://github.com/jfalcou/jitsuen.git" GIT_TAG ${GIT_BRANCH})

## FetchContent has no per-package OPTIONS, so the options of the project are set here.
set(JITSUEN_BUILD_TEST OFF CACHE BOOL "" FORCE)

# make available
FetchContent_MakeAvailable(jitsuen)

add_executable(test_jitsuen ../main.cpp)
target_link_libraries(test_jitsuen PUBLIC jitsuen::jitsuen)
add_test(NAME test_jitsuen COMMAND test_jitsuen)
