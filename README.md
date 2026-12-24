<img src="doc/logo.svg" alt="JITSUEN logo: the turret of a television camera, a teal disc with four lenses" width="8%" align="left"/>

# JITSUEN - Just In Time For The Show

[![Integration](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/jitsuen/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/jitsuen/coverage/)
[![CI](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml?query=event%3Aschedule)

[![Release](https://img.shields.io/github/v/release/jfalcou/jitsuen?style=plastic&label=release)](https://github.com/jfalcou/jitsuen/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)

<br clear="left"/>

**JITSUEN** is a C++20 application for the live demonstration of image kernels, built with the
[COPACABANA](https://jfalcou.github.io/copacabana/) CMake functions. It applies a kernel to a frame, displays the
result, and times each call, so that two versions of an algorithm run one after the other on the same image in front
of an audience. The frame comes from a camera, an image file, or a generator.

![JITSUEN running the bilateral filter on a generated frame, with its source, kernel, parameter, and timing panels](doc/screenshot.png)

## Features

- **Kernels as plugins**: a kernel is a shared library built against the kernel interface of `<jitsuen/kernel.hpp>`.
  The application loads every kernel in the folder `kernels` beside its executable.
- **One kernel per instruction set**: the build compiles each kernel once per instruction set that
  `JITSUEN_KERNEL_ISA` lists. On x86-64, the default list is SSE2, AVX2, and AVX-512, and the application runs these
  variants on the processors that support them.
- **Live sources**: a camera, an image file, or a generated frame, each flipped horizontally or vertically on demand.
  A camera runs in any of its formats, and an image is a PNG or BMP file.
- **Timing**: the time of each call, in milliseconds and in cycles per pixel, with a rolling graph of both.
- **Parameters**: the application shows a slider per kernel parameter. A slider keeps its value when the next kernel
  or instruction set has a parameter of the same name.

## Example

A kernel computes an output frame from an input frame and its parameters, and `JSN_KERNEL` exports its description.
This kernel multiplies every channel by a gain. Saved in the repository folder `kernels/`, it appears in the
application's kernel menu as `gain`, with one entry per instruction set and a slider for the gain:

```cpp
#include <jitsuen/kernel.hpp>

#include <algorithm>
#include <cstdint>

namespace
{
  void apply_gain(jsn::frame const* in, jsn::frame* out, jsn::param const* params)
  {
    auto const gain = params[ 0 ].value;

    for(int y = 0; y < in->height; ++y)
    {
      auto const* src = in->pixels + y * in->stride;
      auto*       dst = out->pixels + y * out->stride;

      for(int i = 0; i < 4 * in->width; ++i)
        dst[ i ] = static_cast<std::uint8_t>(std::min(gain * src[ i ], 255.));
    }
  }

  constexpr jsn::param gain_params[] = {
      {"gain", 0., 4., 1.}
  };
  constexpr jsn::kernel gain_kernel =
      {jsn::interface_version, "gain", JSN_ISA, 1, gain_params, 1, apply_gain};
}

JSN_KERNEL(gain_kernel)
```

## Installation

The application builds from a clone of the repository:

```bash
cmake --preset gcc -DJITSUEN_BUILD_KERNELS=ON -DJITSUEN_BUILD_APPLICATION=ON
cmake --build build/gcc --config Release --target jitsuen-app
build/gcc/bin/Release/jitsuen
```

The build fetches its dependencies with CPM: [EVE](https://jfalcou.github.io/eve) for the kernels, and SDL3 and Dear
ImGui for the application. EVE provides portable SIMD wrappers.

### Running the application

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

### Kernel interface

The kernel interface can also be fetched by [CPM](https://jfalcou.github.io/jitsuen/setup.html#setup-cpm) or by
[FetchContent](https://jfalcou.github.io/jitsuen/setup.html#setup-fetchcontent), or used as an
[installed package](https://jfalcou.github.io/jitsuen/setup.html#setup-install).

## Supported Compilers

**JITSUEN** compiles as C++20 with one of these compilers:

| Compiler | Minimum version |
|---|---|
| GCC | 15 |
| Clang | 22 |
| Apple Clang | macOS 15 default |
| MSVC | Visual Studio 2022 |
| clang-cl | Visual Studio 2022 |

## Documentation

The **JITSUEN** documentation is online at [https://jfalcou.github.io/jitsuen](https://jfalcou.github.io/jitsuen).

## Building and Testing

```bash
cmake -S . -B build -G Ninja
cmake --build build --target jitsuen-test
ctest --test-dir build
```

`cmake --list-presets` lists the presets in `CMakePresets.json`, one per compiler and configuration.

| Option | Default | Effect |
|---|---|---|
| `JITSUEN_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `JITSUEN_BUILD_KERNELS` | `OFF` | adds the kernels of `kernels/` and the target `jitsuen-kernels` |
| `JITSUEN_KERNEL_ISA` | `sse2`, `avx2`, and `avx512` on x86-64, `generic` elsewhere | the kernels' instruction sets, each `<name>` or `<name>=<compiler options>` |
| `JITSUEN_BUILD_APPLICATION` | `OFF` | adds the application and the target `jitsuen-app` |
| `JITSUEN_BUILD_DOCUMENTATION` | `OFF` | adds the target `jitsuen-doxygen` |
| `JITSUEN_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `JITSUEN_ENABLE_COVERAGE` | `OFF` | adds the target `jitsuen-coverage-report` |
| `JITSUEN_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `JITSUEN_EXTERNAL_DEPENDENCIES` | `OFF` | takes the installed dependencies, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |

## Contributing

Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/jitsuen/issues), and changes are submitted as pull
requests.
A pull request follows the [contribution guide](CONTRIBUTING.md).

The project's [pre-commit](https://pre-commit.com/) hooks format the code before each commit, once
`cmake --build build --target jitsuen-setup-hooks` installs them.

Every participant follows the [code of conduct](CODE_OF_CONDUCT.md).

## License

**JITSUEN** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):

```text
Boost Software License - Version 1.0 - August 17th, 2003

Copyright : JITSUEN Project Contributors

Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the
software and accompanying documentation covered by this license (the "Software") to use, reproduce,
display, distribute, execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the
following:

The copyright notices in the Software and this entire statement, including the above license grant,
this restriction and the following disclaimer, must be included in all copies of the Software, in
whole or in part, and all derivative works of the Software, unless such copies or derivative works
are solely in the form of machine-executable object code generated by a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND
NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE
BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
