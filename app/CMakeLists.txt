##======================================================================================================================
##  JITSUEN - Just In Time For The Show
##  Copyright : JITSUEN Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
jitsuen_get_package(SDL3)
find_package(Threads REQUIRED)

if(NOT JITSUEN_EXTERNAL_DEPENDENCIES)
  CPMGetPackage(imgui)
elseif(NOT imgui_SOURCE_DIR)
  message(FATAL_ERROR "[${PROJECT_NAME}] - the application needs imgui_SOURCE_DIR, the sources of Dear ImGui")
endif()

add_library(
  jitsuen_imgui STATIC EXCLUDE_FROM_ALL
  ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp)
target_include_directories(jitsuen_imgui SYSTEM PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(jitsuen_imgui PUBLIC SDL3::SDL3)

add_executable(jitsuen-app EXCLUDE_FROM_ALL main.cpp)
target_link_libraries(jitsuen-app PRIVATE jitsuen::jitsuen jitsuen_flags jitsuen_imgui SDL3::SDL3 Threads::Threads)
set_target_properties(
  jitsuen-app PROPERTIES OUTPUT_NAME jitsuen RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin/$<CONFIG>"
                         EXCLUDE_FROM_DEFAULT_BUILD TRUE)

if(TARGET jitsuen-kernels)
  add_dependencies(jitsuen-app jitsuen-kernels)
endif()
