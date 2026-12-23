# JITSUEN

[![Release](https://img.shields.io/github/v/release/jfalcou/jitsuen?style=plastic&label=release)](https://github.com/jfalcou/jitsuen/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.com/channels/692734675726237696/692735300522344468)
[![Integration](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/jitsuen/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/jitsuen/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/jitsuen/coverage/)
[![CI](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/jitsuen/actions/workflows/ci.yml?query=event%3Aschedule)

Just In Time For The Show

**JITSUEN** is a stage for the live demonstration of image kernels. An application loads a kernel at
run time, applies it to a frame, and displays the time the kernel takes, so that two versions of one
algorithm are compared on the same image in front of an audience.

A kernel is a shared library. Its source is written in C++ against the kernel interface of
`jitsuen/kernel.hpp`, which describes a kernel by its name, its instruction set, its parameters, and
the function that computes an output frame from an input frame. The types of the interface have a C
layout, so a kernel and the application can be built by two compilers.

This repository contains the kernel interface. The application is not written yet.

## Building the tests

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

## License

**JITSUEN** is distributed under the [Boost Software License 1.0](LICENSE.md).
