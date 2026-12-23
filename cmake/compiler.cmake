##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================

##======================================================================================================================
## Compiler flags of every target the project compiles
##======================================================================================================================
add_library(jitsuen_flags INTERFACE)

## Held in a variable so the calls below stay on one line: a wrapped argument list aligns its continuation on the
## column the list opens at, which moves with the length of the target's name.
set(JITSUEN_WARNINGS -Werror -Wall -Wextra -Wunused-variable -Wshadow)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(jitsuen_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W3 /EHsc>)
  else()
    target_compile_options(jitsuen_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:${JITSUEN_WARNINGS} -Wdocumentation>)
  endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  target_compile_options(jitsuen_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W3 /EHsc /Zc:preprocessor>)
else()
  target_compile_options(jitsuen_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:${JITSUEN_WARNINGS}>)
endif()

##======================================================================================================================
## Compiler options for Tests
##======================================================================================================================
if(JITSUEN_BUILD_TEST)
  add_library(jitsuen_tests INTERFACE)

  target_compile_features(jitsuen_tests INTERFACE cxx_std_20)
  target_include_directories(jitsuen_tests INTERFACE ${PROJECT_SOURCE_DIR}/test ${PROJECT_SOURCE_DIR}/include)
  target_link_libraries(jitsuen_tests INTERFACE jitsuen_flags tts::tts)
endif()
