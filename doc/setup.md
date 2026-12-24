Installation {#setup}
============

# Prerequisites

- C++ standard: C++20.
- Compilers tested in CI:
  - GCC 15 and 16
  - Clang 22
  - Apple Clang, on macOS 15
  - MSVC and clang-cl, with Visual Studio 2022
- CMake 3.24 or later.

When it is configured, the **JITSUEN** CMake project fetches the **COPACABANA** CMake functions it is built with, and
the kernels and the application fetch their dependencies with CPM:

- the kernels: [EVE](https://jfalcou.github.io/eve), which provides portable SIMD wrappers.
- the application: SDL3 and Dear ImGui.

# Application {#setup-application}

The application builds from a clone of the repository, with its kernels:

```bash
git clone https://github.com/jfalcou/jitsuen.git jitsuen
cd jitsuen
cmake --preset gcc -DJITSUEN_BUILD_KERNELS=ON -DJITSUEN_BUILD_APPLICATION=ON
cmake --build build/gcc --config Release --target jitsuen-app
build/gcc/bin/Release/jitsuen
```

## Command line {#setup-command-line}

The application reads its kernels from the folder `kernels` beside its executable, where the build writes them.

The application's command line takes these options:

```
jitsuen [--kernels <folder>] [--kernel <name>] [--camera <index> [--format <index>]] [--shot <png file>] [<image file>]
```

- With `--kernels <folder>`, the application reads the kernels from that folder.
- With `--kernel <name>`, the application starts with the kernel of that name. Without it, the application starts with
  no kernel.
- With `--camera <index>`, the application starts with the camera at that index in the camera menu.
- With `--format <index>` after `--camera`, the application opens that camera in the format at that index in its
  format menu.
- With `--shot`, the application renders three frames, saves the last one as a PNG file, and quits.
- An image file given as an argument replaces the generated frame as the first source.

# Kernel interface {#setup-interface}

Linking `jitsuen::jitsuen` sets the include path and the C++ standard of the kernel interface and of the loader. The
target also links the `dlopen` system library, where one exists.

## CPM {#setup-cpm}

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage(NAME jitsuen GIT_REPOSITORY "https://github.com/jfalcou/jitsuen.git" GIT_TAG main)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE jitsuen::jitsuen)
```

## FetchContent {#setup-fetchcontent}

FetchContent declares the library and makes its target available:

```cmake
include(FetchContent)
FetchContent_Declare(jitsuen GIT_REPOSITORY "https://github.com/jfalcou/jitsuen.git" GIT_TAG main)
FetchContent_MakeAvailable(jitsuen)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE jitsuen::jitsuen)
```

## Installed package {#setup-install}

The kernel interface and the loader are header-only, so they install without a build step, under a prefix the user
chooses:

```bash
git clone https://github.com/jfalcou/jitsuen.git jitsuen
cmake -S jitsuen -B jitsuen/build -G Ninja -DJITSUEN_BUILD_TEST=OFF
cmake --install jitsuen/build --prefix <prefix>
```

A project configured with `-DCMAKE_PREFIX_PATH=<prefix>` finds the library with:

```cmake
find_package(jitsuen CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE jitsuen::jitsuen)
```

# First program {#setup-first}

The program prints the library version:

@godbolt{doc/version/version.cpp,snippet}
