##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.24)
project(jitsuen LANGUAGES CXX)

##======================================================================================================================
include(${PROJECT_SOURCE_DIR}/cmake/dependencies.cmake)

##======================================================================================================================
## Project setup via copacabana
##======================================================================================================================
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake ${COPACABANA_SOURCE_DIR}/copacabana/cmake)
include(${COPACABANA_SOURCE_DIR}/copacabana/cmake/copacabana.cmake)
copa_project_version(
  MAJOR 0
  MINOR 1
  PATCH 0
  REPOSITORY https://github.com/jfalcou/jitsuen)

##======================================================================================================================
## Options, each remembered for the summary below
##======================================================================================================================
copa_add_option(JITSUEN_BUILD_TEST "Build tests for JITSUEN" ON LABEL "Unit tests")
copa_add_option(JITSUEN_BUILD_KERNELS "Build the kernels of JITSUEN" OFF LABEL "Kernels")
copa_add_option(JITSUEN_BUILD_APPLICATION "Build the application of JITSUEN" OFF LABEL "Application")
copa_add_option(JITSUEN_BUILD_DOCUMENTATION "Build Doxygen for JITSUEN" OFF LABEL "Doxygen")
copa_add_option(JITSUEN_ENABLE_SANITIZERS "Build tests with AddressSanitizer + UndefinedBehaviorSanitizer" OFF
                LABEL "Sanitizers")
copa_add_option(JITSUEN_ENABLE_COVERAGE "Build tests with code coverage instrumentation" OFF LABEL "Coverage")
copa_add_option(JITSUEN_COMPILE_COST "Measure what every test unit costs to compile" OFF LABEL "Compile cost")
copa_add_option(JITSUEN_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF
                LABEL "External dependencies")

if(JITSUEN_BUILD_TEST)
  ## Where a package declared in dependencies.cmake is fetched: the option exists here and not before.
  jitsuen_get_package(TTS)
endif()

if(JITSUEN_BUILD_TEST OR JITSUEN_BUILD_KERNELS OR JITSUEN_BUILD_APPLICATION)
  include(${PROJECT_SOURCE_DIR}/cmake/compiler.cmake)
endif()

##======================================================================================================================
## Summary Display, which the QUIET option of the project silences on its own. QUIET_OPTION is for the calls
## below.
##======================================================================================================================
copa_show_options()

if(NOT JITSUEN_QUIET)
  set(QUIET_OPTION "")
else()
  set(QUIET_OPTION "QUIET")
endif()

##======================================================================================================================
## Pre-commit hooks setup targets
##======================================================================================================================
copa_setup_precommit_hooks(${QUIET_OPTION})

##======================================================================================================================
## Install Process setup
##======================================================================================================================
copa_setup_install(
  LIBRARY jitsuen
  FEATURES cxx_std_20
  DOC ${PROJECT_SOURCE_DIR}/LICENSE.md
  INCLUDE ${PROJECT_SOURCE_DIR}/include/jitsuen)
target_link_libraries(jitsuen_lib INTERFACE ${CMAKE_DL_LIBS})

##======================================================================================================================
## Kernels setup
##======================================================================================================================
if(JITSUEN_BUILD_KERNELS)
  add_subdirectory(kernels)
endif()

##======================================================================================================================
## Application setup
##======================================================================================================================
if(JITSUEN_BUILD_APPLICATION)
  add_subdirectory(app)
endif()

##======================================================================================================================
## Setup doxygen
##======================================================================================================================
if(JITSUEN_BUILD_DOCUMENTATION)
  copa_setup_doxygen(
    ${QUIET_OPTION}
    TARGET jitsuen-doxygen
    DESTINATION "${PROJECT_BINARY_DIR}/doc"
    GODBOLT_LIBRARIES jitsuen
    COLOR_HUE 177
    COLOR_SATURATION 50
    COLOR_LIGHTNESS 32)
endif()

##======================================================================================================================
## Tests setup
##======================================================================================================================
if(JITSUEN_BUILD_TEST)
  if(JITSUEN_ENABLE_SANITIZERS)
    copa_setup_sanitizers(jitsuen_tests ENABLE_ASAN ENABLE_UBSAN)
  endif()

  enable_testing()
  add_subdirectory(test)

  # After the test targets exist, so the coverage targets can depend on them
  if(JITSUEN_ENABLE_COVERAGE)
    copa_setup_coverage(jitsuen_tests)
  endif()

  # clang only: -fproc-stat-report is its flag. After the test targets, as the measurement rebuilds them.
  if(JITSUEN_COMPILE_COST)
    copa_setup_compile_cost(jitsuen_tests)
  endif()
endif()
