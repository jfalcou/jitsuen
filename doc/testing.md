Testing JITSUEN {#testing}
==============

# Running the tests {#testing-run}

The tests build and run from the repository root:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target jitsuen-test
ctest --test-dir build
```

The tests are outside the default target, so `cmake --build build` alone builds none of them.

`ctest -R` runs the tests whose name matches a regular expression, as in
`ctest --test-dir build -R unit.loader.exe`.

The presets in `CMakePresets.json` are listed by `cmake --list-presets`, and there is one per compiler and
configuration. `cmake --preset gcc` configures the build tree `build/gcc` with a multi-configuration generator, so
`ctest --preset gcc -C Debug` runs the tests of the `Debug` configuration. Each preset has its tree under `build/`.

The kernel interface and loader tests, and the kernel examples, use [TTS](https://jfalcou.github.io/tts/), which the
configuration fetches with CPM.

# CMake options {#testing-options}

The build takes these CMake options:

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

Options are passed on the configure line, as in `cmake -S . -B build-sanitize -G Ninja -DJITSUEN_ENABLE_SANITIZERS=ON`.

# Test layout {#testing-layout}

The `test` directory has four kinds of files:

- `test/unit`: each source file is compiled to the test program `unit.<file>.exe`. A `static_assert` checks a
  constant expression while the file compiles, and `main` returns a nonzero value when one of its checks fails.
- `test/doc`: each source file is an example that a page shows with `@godbolt` or `@snippet`, compiled to the program
  `doc.<folder>.<file>.exe`.
- `test/fixture`: each source file is built as a library of its own, which a test of `test/unit` loads. A fixture is
  a valid kernel or a library the loader must refuse. The tests build their own fixtures, so they need none of the
  kernels in `kernels/`.
- `test/integration`: the projects that the integration workflow builds. Each gets **JITSUEN** in one of three ways:
  by CPM, by FetchContent, or as an installed package.

A source file added to `test/unit`, `test/doc`, or `test/fixture` becomes a test or a fixture at the next build, which
collects the `.cpp` files of these directories again. A unit test source file begins with the license banner, as
`test/unit/version.cpp` does:

@include unit/version.cpp
