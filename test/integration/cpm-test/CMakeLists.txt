##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.18)
project(jitsuen-cpm-test LANGUAGES CXX)
enable_testing()

message(STATUS "Testing CPM for branch ${GIT_BRANCH}")

# Setup CPM
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/CPM.cmake)

# Add dependencies
CPMAddPackage(
  NAME jitsuen
  GIT_REPOSITORY "https://github.com/jfalcou/jitsuen.git"
  GIT_TAG "${GIT_BRANCH}"
  OPTIONS "JITSUEN_BUILD_TEST OFF")

# Use jitsuen
add_executable(test_jitsuen ../main.cpp)
target_link_libraries(test_jitsuen PUBLIC jitsuen::jitsuen)
add_test(NAME test_jitsuen COMMAND test_jitsuen)
