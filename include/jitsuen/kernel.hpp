//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <cstdint>

namespace jsn
{
  //! @ingroup jitsuen_interface_version
  //!
  //! `jsn::interface_version` is the value a kernel writes in jsn::kernel::version. It changes
  //! with the layout of the interface types, and the application refuses a kernel whose
  //! version differs from its own.
  //!
  //! @groupheader{Header file}
  //!
  //! @code
  //! #include <jitsuen/kernel.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @snippet{trimleft} doc/kernel/gain.cpp kernel
  inline constexpr int interface_version = 2;

  //! @ingroup jitsuen_kernels
  //! @brief Image read or written by a kernel
  //!
  //! A pixel is four bytes: red, green, blue, and alpha.
  //! The row `y` starts at `pixels + y * stride`.
  //!
  //! @groupheader{Header file}
  //!
  //! @code
  //! #include <jitsuen/kernel.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @snippet{trimleft} doc/kernel/gain.cpp kernel
  struct frame
  {
    std::uint8_t* pixels; //!< First byte of the first row
    int           width;  //!< Number of pixels in a row
    int           height; //!< Number of rows
    int           stride; //!< Number of bytes between the starts of two consecutive rows
  };

  //! @ingroup jitsuen_kernels
  //! @brief Named value passed to a kernel at each call
  //!
  //! @groupheader{Header file}
  //!
  //! @code
  //! #include <jitsuen/kernel.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @snippet{trimleft} doc/kernel/gain.cpp kernel
  struct param
  {
    char const* name;  //!< Name of the parameter
    double      min;   //!< Smallest value
    double      max;   //!< Largest value
    double      value; //!< Initial value in a description, current value in a call
  };

  //! @ingroup jitsuen_kernels
  //! @brief Description of a kernel
  //!
  //! @groupheader{Header file}
  //!
  //! @code
  //! #include <jitsuen/kernel.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @snippet{trimleft} doc/kernel/gain.cpp kernel
  struct kernel
  {
    int          version; //!< Value of jsn::interface_version at the build of the kernel
    char const*  name;    //!< Name of the kernel
    char const*  isa;     //!< Name of the instruction set the kernel is built for
    int          inputs;  //!< Number of frames the kernel reads, 0 or 1
    param const* params;  //!< First of the `count` parameters
    int          count;   //!< Number of parameters

    //! @brief Computes `out` from `in`
    //!
    //! `in` is null when jsn::kernel::inputs is 0, and has the width and the height of `out`
    //! otherwise.
    //!
    //! `params` points to `count` parameters, in the order of jsn::kernel::params.
    void (*process)(frame const* in, frame* out, param const* params);
  };
}

//! @ingroup jitsuen_jsn_isa
//!
//! `JSN_ISA` is the string a kernel's source assigns to jsn::kernel::isa. Its default is
//! `"generic"`. Each kernel build defines `JSN_ISA` as the name of its instruction set, and
//! the libraries built from the same source then have distinct names. A definition given before the
//! header, such as the compiler option `-DJSN_ISA="avx2"`, replaces the default.
//!
//! @groupheader{Header file}
//!
//! @code
//! #include <jitsuen/kernel.hpp>
//! @endcode
//!
//! @groupheader{Example}
//! @snippet{trimleft} doc/kernel/gain.cpp kernel
#if !defined(JSN_ISA)
#define JSN_ISA "generic"
#endif

//! @ingroup jitsuen_jsn_kernel
//!
//! `JSN_KERNEL(k)` defines the function `jsn_describe`, with C linkage, which returns the address
//! of `k`. The library exports that function, by `__declspec(dllexport)` on Windows and by the
//! default visibility elsewhere. The application reads the description of a loaded kernel through
//! that function, so a kernel uses the macro once, at global scope.
//!
//! Every object with static storage duration in a kernel, `k` included, must be
//! constant-initialized. The application loads every kernel in its folder, including those built
//! for an instruction set the processor lacks. Dynamic initialization runs at load time, so it
//! would execute the instructions of a kernel the processor cannot run.
//!
//! @groupheader{Header file}
//!
//! @code
//! #include <jitsuen/kernel.hpp>
//! @endcode
//!
//! **Parameters**
//!
//! * `k`: Object of type jsn::kernel with static storage duration.
//!
//! @groupheader{Example}
//! @snippet{trimleft} doc/kernel/gain.cpp kernel
#if defined(_WIN32)
#define JSN_KERNEL(k)                                                                              \
  extern "C" __declspec(dllexport) jsn::kernel const* jsn_describe() { return &(k); }
#else
#define JSN_KERNEL(k)                                                                              \
  extern "C" __attribute__((visibility("default"))) jsn::kernel const* jsn_describe()              \
  {                                                                                                \
    return &(k);                                                                                   \
  }
#endif
