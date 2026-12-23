##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
include(CheckCXXCompilerFlag)
jitsuen_get_package(EVE)

set(JITSUEN_DEFAULT_KERNEL_ISA "generic")

if(MSVC AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
  set(JITSUEN_DEFAULT_KERNEL_ISA "sse2;avx2=/arch:AVX2;avx512=/arch:AVX512")
elseif(NOT MSVC AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
  set(JITSUEN_DEFAULT_KERNEL_ISA "sse2=-march=x86-64;avx2=-march=x86-64-v3;avx512=-march=x86-64-v4")
endif()

set(JITSUEN_KERNEL_ISA "${JITSUEN_DEFAULT_KERNEL_ISA}"
    CACHE STRING "Instruction sets of the kernels, each <name> or <name>=<compiler options>")

## Builds a kernel source as one MODULE library per entry of JITSUEN_KERNEL_ISA, each exporting jsn_describe alone
function(jitsuen_add_kernel source)
  cmake_path(GET source STEM name)

  foreach(entry IN LISTS JITSUEN_KERNEL_ISA)
    if(NOT entry MATCHES "^([A-Za-z0-9][A-Za-z0-9_+-]*)(=(.*))?$")
      message(FATAL_ERROR "[${PROJECT_NAME}] - JITSUEN_KERNEL_ISA: '${entry}' is neither <name> nor <name>=<options>")
    endif()

    set(isa "${CMAKE_MATCH_1}")
    set(options "${CMAKE_MATCH_3}")
    set(target "kernel.${name}.${isa}")

    add_library(${target} MODULE EXCLUDE_FROM_ALL ${source})
    target_link_libraries(${target} PRIVATE jitsuen::jitsuen jitsuen_flags eve::eve)
    target_compile_definitions(${target} PRIVATE JSN_ISA="${isa}")

    if(NOT options STREQUAL "")
      string(MD5 checked "${options}")
      set(CMAKE_REQUIRED_QUIET ON)
      check_cxx_compiler_flag("${options}" JITSUEN_KERNEL_OPTIONS_${checked})

      if(NOT JITSUEN_KERNEL_OPTIONS_${checked})
        message(FATAL_ERROR "[${PROJECT_NAME}] - JITSUEN_KERNEL_ISA: the compiler refuses '${options}' of '${isa}'")
      endif()

      target_compile_options(${target} PRIVATE "SHELL:${options}")
    endif()

    if(APPLE)
      target_link_options(${target} PRIVATE "LINKER:-exported_symbol,_jsn_describe")
    elseif(UNIX)
      target_link_options(${target} PRIVATE "LINKER:--version-script=${CMAKE_CURRENT_FUNCTION_LIST_DIR}/exports.map")
    endif()

    set_target_properties(
      ${target}
      PROPERTIES PREFIX ""
                 OUTPUT_NAME "${name}_${isa}"
                 LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin/$<CONFIG>/kernels"
                 CXX_VISIBILITY_PRESET hidden
                 VISIBILITY_INLINES_HIDDEN ON
                 EXCLUDE_FROM_DEFAULT_BUILD TRUE)
    add_dependencies(jitsuen-kernels ${target})
  endforeach()
endfunction()

add_custom_target(jitsuen-kernels COMMENT "[${PROJECT_NAME}] - Building every kernel")

file(GLOB JITSUEN_KERNEL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

foreach(source IN LISTS JITSUEN_KERNEL_SOURCES)
  jitsuen_add_kernel(${source})
endforeach()
