<img src="https://raw.githubusercontent.com/jfalcou/jitsuen/refs/heads/main/doc/logo.svg" alt="JITSUEN logo: the turret of a television camera, a teal disc with four lenses" data-canonical-src="https://jfalcou.github.io/jitsuen/logo.svg" align="left" width="8%" height="8%" />

# JITSUEN - Just In Time For The Show

[![Release](https://img.shields.io/github/v/release/jfalcou/jitsuen?style=plastic&label=release)](https://github.com/jfalcou/jitsuen/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.com/channels/692734675726237696/692735300522344468)
[![Integration](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/jitsuen/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/jitsuen/coverage/)
[![CI](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml?query=event%3Aschedule)

**JITSUEN** is an application for the live demonstration of image kernels. It applies a kernel to
a frame, displays the result, and times each call, so that two versions of an algorithm run one
after the other on the same image in front of an audience. The frame comes from a camera, an image
file, or a generator.

<br clear="left"/>

![JITSUEN running the bilateral filter on a generated frame, with its source, kernel, parameter, and timing panels](https://raw.githubusercontent.com/jfalcou/jitsuen/refs/heads/main/doc/screenshot.png)

## Features

- **Kernels as plugins**: a kernel is a shared library built against the kernel interface of
  `jitsuen/kernel.hpp`. The application loads every kernel in the folder `kernels` beside its
  executable.
- **One kernel per instruction set**: the build compiles each kernel once per instruction set that
  `JITSUEN_KERNEL_ISA` lists, and the application runs the variants the processor supports. On
  x86-64, the default list is SSE2, AVX2, and AVX-512.
- **Live sources**: a camera, an image file, or a generated frame, each flipped horizontally or
  vertically on demand. A camera runs in any of its formats, and an image is a PNG or BMP file.
- **Timing**: the time of each call, in milliseconds and in cycles per pixel, with a rolling graph
  of both.
- **Parameters**: the application shows a slider per kernel parameter. A slider keeps its
  value when the next kernel or instruction set has a parameter of the same name.
- **Hot reload**: the application watches each kernel's source, rebuilds the kernel when its
  source changes, and loads the new library without a restart.

## Example

A kernel computes an output frame from an input frame and its parameters, and `JSN_KERNEL`
exports its description. This kernel multiplies every channel by a gain. Saved in `kernels/`, it
appears in the application's kernel menu as `gain`, with one entry per instruction set and a
slider for the gain:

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

### Running the application

The application reads its kernels from the folder `kernels` beside its executable, where the build
writes them.

The application's command line takes these options:

```
jitsuen [--kernels <folder>] [--kernel <name>] [--camera <index> [--format <index>]] [--shot <png file>] [<image file>]
```

- `--kernels` reads the kernels from another folder.
- `--kernel` selects the kernel the application starts with. Without it, the application starts
  with no kernel.
- `--camera` and `--format` select the starting camera and its format, by their index in the
  menus.
- `--shot` renders three frames, saves the last one as a PNG file, and quits.
- An image file given as an argument replaces the generated frame as the first source.

## Installation

```bash
cmake --preset gcc -DJITSUEN_BUILD_KERNELS=ON -DJITSUEN_BUILD_APPLICATION=ON
cmake --build build/gcc --config Release --target jitsuen-app
build/gcc/bin/Release/jitsuen
```

The CMake configuration fetches SDL3, Dear ImGui, and [EVE](https://jfalcou.github.io/eve) with
CPM. EVE provides portable SIMD wrappers.

## Supported Compilers

**JITSUEN** is written in C++20, and the CI builds it with these compilers:

- Linux: g++ 15 and 16, and clang++ 22.
- macOS: Apple clang.
- Windows: MSVC and clang-cl.

## Documentation

The kernel interface and the loader are documented at
[jfalcou.github.io/jitsuen](https://jfalcou.github.io/jitsuen).

## Building and Testing

The `gcc` and `clang` presets configure a build tree under `build/`. The target `jitsuen-test`
builds every test, and `ctest` runs them in the `Debug` configuration.

```bash
cmake --preset gcc
cmake --build --preset gcc --target jitsuen-test
ctest --preset gcc -C Debug
```

`JITSUEN_BUILD_DOCUMENTATION=ON` adds the `jitsuen-doxygen` target, `JITSUEN_ENABLE_SANITIZERS=ON`
builds the tests under ASan and UBSan, and `JITSUEN_ENABLE_COVERAGE=ON` adds the
`jitsuen-coverage-report` target.

## Contributing

The steps to report a bug and to submit a pull request are in [CONTRIBUTING.md](CONTRIBUTING.md).

## License

**JITSUEN** is distributed under the [Boost Software License 1.0](LICENSE.md).
