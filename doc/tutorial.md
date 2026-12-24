Tutorial {#tutorial}
========

A **JITSUEN** kernel is a function that computes an output frame from an input frame and its parameter values,
compiled into a shared library that the application loads at run time. Its source defines the function and a
jsn::kernel description, which #JSN_KERNEL exports. The kernel built here inverts the frame colors by an amount that an
application slider sets.

# Processing function {#tutorial-process}

The processing function receives the input frame, the output frame, and the current parameter values.

A jsn::frame has four bytes per pixel: red, green, blue, and alpha. Its row `y` starts at `pixels + y * stride`, and
the stride can exceed four times the width.

The two frames of a call are of the same width and height, which lets one loop walk both. The function moves each color
channel toward its complement by the value of `params[0]`, and copies the alpha channel:

@snippet{trimleft} doc/tutorial/invert.cpp process

# Description {#tutorial-description}

A jsn::param gives a parameter its name, its two bounds, and its initial value, and the application shows one slider
per parameter.

A jsn::kernel gives, in this order:

- jsn::interface_version, which the application compares to its own before it reads any other member.
- the kernel name, which the kernel menu shows.
- the name of the build's instruction set, #JSN_ISA.
- the number of frames the kernel reads, 0 or 1.
- a pointer to the parameters, and their number.
- the processing function.

The description and its parameters are `constexpr` objects:

@snippet{trimleft} doc/tutorial/invert.cpp description

# Export {#tutorial-export}

The macro #JSN_KERNEL defines the function `jsn_describe`, with C linkage, which returns the address of the description.
The application finds that function by its name in the library, so a kernel uses the macro once, at global scope:

@snippet{trimleft} doc/tutorial/invert.cpp export

@warning Every object with static storage duration in a kernel must be constant-initialized. The application loads
every kernel in its folder, including those built for an instruction set the processor lacks, and a dynamic
initialization runs at load time with the instructions of that set.

# Testing a kernel {#tutorial-testing}

A test calls a kernel without the application through `jsn_describe`, on frames whose pixels it owns. That function
is declared by #JSN_KERNEL alone, so the test is compiled in the same translation unit as the kernel, after the macro.
This [TTS](https://jfalcou.github.io/tts/) test calls the kernel on two pixels with an amount of 1:

@snippet{trimleft} doc/tutorial/invert.cpp call

# Kernels without input {#tutorial-generator}

When its description declares 0 input frames, a kernel computes its frame from its parameters alone, and receives a null
input frame. The application then requests no frame from its source. This kernel ramps its red channel along each row
and its green channel along each column, and takes its blue channel from its parameter. Its test follows it in the same
file:

@godbolt{doc/tutorial/gradient.cpp,snippet}

# Instruction sets {#tutorial-isa}

With `JITSUEN_BUILD_KERNELS` set to `ON`, each source of the repository folder `kernels/` is compiled once per entry of
the CMake list `JITSUEN_KERNEL_ISA`, without a new configure step after a source is added. An entry is a name, or a name
and the compiler options of its instruction set. On x86-64, the default list depends on the compiler:

- g++ and clang: `sse2=-march=x86-64`, `avx2=-march=x86-64-v3`, and `avx512=-march=x86-64-v4`.
- MSVC: `sse2`, `avx2=/arch:AVX2`, and `avx512=/arch:AVX512`.

Other processors only have the default entry `generic`, without options.

Each build defines #JSN_ISA as its entry name. It writes the library `<source>_<name>` in the folder
`bin/<configuration>/kernels` of the build tree, where the application reads its kernels. The library suffix is `.so`,
or `.dll` on Windows. The target `jitsuen-kernels` builds every kernel, here for SSE2 and for the build machine's
processor:

```bash
cmake --preset gcc -DJITSUEN_BUILD_KERNELS=ON "-DJITSUEN_KERNEL_ISA=sse2=-march=x86-64;native=-march=native"
cmake --build build/gcc --config Release --target jitsuen-kernels
```

@warning The application checks processor support for the instruction sets named `sse2`, `avx2`, and `avx512` alone.
It calls a kernel built for any other instruction set, whether the processor supports that set or not.

# Loading a kernel {#tutorial-loading}

jsn::library loads a kernel from its file. Its status is jsn::load_status::loaded when the library defines
`jsn_describe` and the kernel was built for the current jsn::interface_version. A `library` with that status also
converts to `true`. The description that jsn::library::description returns stays valid while the library is loaded. This
program loads the AVX2 build of the gain kernel, or the file its command line names:

@godbolt{doc/loader/library.cpp,snippet}
