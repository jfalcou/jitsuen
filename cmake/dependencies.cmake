##======================================================================================================================
##  SPDX-FileCopyrightText: JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================

##======================================================================================================================
## Take the dependencies from the environment, without CPM
##======================================================================================================================
option(JITSUEN_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF)

##======================================================================================================================
## Retrieve a package declared below, from the environment or by CPM
##======================================================================================================================
macro(jitsuen_get_package name)
  if(JITSUEN_EXTERNAL_DEPENDENCIES)
    find_package(${name} CONFIG REQUIRED)
  else()
    CPMGetPackage(${name})
  endif()
endmacro()

if(JITSUEN_EXTERNAL_DEPENDENCIES)
  if(NOT COPACABANA_SOURCE_DIR)
    message(FATAL_ERROR "[${PROJECT_NAME}] - dependencies from the environment need COPACABANA_SOURCE_DIR")
  endif()
  return()
endif()

include(${CMAKE_CURRENT_LIST_DIR}/CPM.cmake)

##======================================================================================================================
## Retrieve dependencies
##======================================================================================================================
CPMAddPackage(
  NAME COPACABANA
  GITHUB_REPOSITORY jfalcou/copacabana
  VERSION 10.1.0
  GIT_TAG 7cee1b4fbe0af95579dce8f39d92830383e9b51c)

CPMDeclarePackage(
  TTS
  NAME TTS
  GITHUB_REPOSITORY jfalcou/tts
  GIT_TAG 00e1350653aaf18ee1610e58aaadce54a3d5acf0 # v4.1.0
  SYSTEM YES
  OPTIONS "TTS_BUILD_TEST OFF" "TTS_BUILD_DOCUMENTATION OFF" "TTS_QUIET ON")

CPMDeclarePackage(
  SDL3
  NAME SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG 4efb4a0d95e8187a77f2574d197e6843e483c5bf # release-3.4.22
  SYSTEM YES
  EXCLUDE_FROM_ALL YES
  OPTIONS "SDL_SHARED OFF" "SDL_STATIC ON" "SDL_TEST_LIBRARY OFF" "SDL_EXAMPLES OFF" "SDL_INSTALL OFF")

CPMDeclarePackage(
  imgui
  NAME imgui
  GITHUB_REPOSITORY ocornut/imgui
  GIT_TAG 1ddd7ee13d12cf2663ca175141e38398fab39711 # v1.93.1
  DOWNLOAD_ONLY YES)

CPMDeclarePackage(
  EVE
  NAME EVE
  GITHUB_REPOSITORY jfalcou/eve
  GIT_TAG ef1d0c1f51b81ea2060ad631336a70c6f4142f20
  SYSTEM YES
  EXCLUDE_FROM_ALL YES
  OPTIONS "EVE_BUILD_TEST OFF" "EVE_BUILD_DOCUMENTATION OFF" "EVE_BUILD_BENCHMARKS OFF")
