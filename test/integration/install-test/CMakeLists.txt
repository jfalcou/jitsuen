##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.22)
project(jitsuen-install-test LANGUAGES CXX)
enable_testing()

find_package(jitsuen CONFIG REQUIRED)
add_executable(test_jitsuen ../main.cpp)
target_link_libraries(test_jitsuen PUBLIC jitsuen::jitsuen)
add_test(NAME test_jitsuen COMMAND test_jitsuen)
