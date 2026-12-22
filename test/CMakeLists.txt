##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()

copa_glob_unit(QUIET PATTERN "unit/*.cpp" INTERFACE jitsuen_tests)
copa_glob_unit(QUIET PATTERN "doc/*/*.cpp" INTERFACE jitsuen_tests)

file(GLOB JITSUEN_FIXTURE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/fixture/*.cpp")

foreach(source IN LISTS JITSUEN_FIXTURE_SOURCES)
  cmake_path(GET source STEM name)
  add_library(fixture.${name} MODULE EXCLUDE_FROM_ALL ${source})
  target_link_libraries(fixture.${name} PRIVATE jitsuen::jitsuen jitsuen_flags)
  set_target_properties(fixture.${name} PROPERTIES PREFIX "" OUTPUT_NAME "${name}" EXCLUDE_FROM_DEFAULT_BUILD TRUE)
  add_dependencies(unit.loader.exe fixture.${name})
endforeach()

target_compile_definitions(unit.loader.exe PRIVATE JSN_FIXTURE_DIRECTORY="$<TARGET_FILE_DIR:fixture.valid>"
                                                   JSN_FIXTURE_SUFFIX="${CMAKE_SHARED_MODULE_SUFFIX}")
