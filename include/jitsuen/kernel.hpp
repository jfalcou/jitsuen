//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <cstdint>

//======================================================================================================================
//! @defgroup jitsuen_kernels Kernel Interface
//! @brief Types and macro describing a kernel to the application
//!
//! A kernel is a shared library loaded at run time. Its source defines one object of type
//! jsn::kernel and exports it with #JSN_KERNEL.
//!
//! Every member of these types is a pointer, an integer, or a floating-point value, so a kernel and
//! the application can come from two compilers.
//======================================================================================================================

namespace jsn
{
  //! @defgroup jitsuen_interface_version jsn::interface_version
  //! @ingroup jitsuen_kernels
  //! @brief Version of the kernel interface

  //! @ingroup jitsuen_interface_version
  //!
  //! `jsn::interface_version` is the value a kernel writes in jsn::kernel::version. It changes
  //! with the layout of the types of the interface, and the application refuses a kernel whose
  //! version differs from its own.
  //!
  //! @groupheader{Example}
  //! @include doc/kernel/gain.cpp
  inline constexpr int interface_version = 2;

  //! @ingroup jitsuen_kernels
  //! @brief Image read or written by a kernel
  //!
  //! A pixel is four bytes: red, green, blue, and alpha.
  //! The row `y` starts at `pixels + y * stride`.
  struct frame
  {
    std::uint8_t* pixels; //!< First byte of the first row
    int           width;  //!< Number of pixels in a row
    int           height; //!< Number of rows
    int           stride; //!< Number of bytes between the starts of two consecutive rows
  };

  //! @ingroup jitsuen_kernels
  //! @brief Named value passed to a kernel at each call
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
  //! @groupheader{Example}
  //! @include doc/kernel/gain.cpp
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

//======================================================================================================================
//! @defgroup jitsuen_jsn_isa JSN_ISA
//! @ingroup jitsuen_kernels
//! @brief Name of the instruction set a kernel is built for
//======================================================================================================================

//! @ingroup jitsuen_jsn_isa
//!
//! `JSN_ISA` is the string a kernel's source assigns to jsn::kernel::isa. Its default is
//! `"generic"`. Each build of a kernel defines `JSN_ISA` as the name of its instruction set, so
//! the libraries built from one source have distinct names.
//!
//! @groupheader{Example}
//! @include doc/kernel/gain.cpp
#if !defined(JSN_ISA)
#define JSN_ISA "generic"
#endif

//======================================================================================================================
//! @defgroup jitsuen_jsn_kernel JSN_KERNEL
//! @ingroup jitsuen_kernels
//! @brief Export of the description of a kernel
//======================================================================================================================

//! @ingroup jitsuen_jsn_kernel
//!
//! `JSN_KERNEL(k)` defines the function `jsn_describe`, with C linkage, which returns the address
//! of `k`. The application reads the description of a loaded kernel through that function, so a
//! kernel uses the macro once, at global scope.
//!
//! Every object with static storage duration in a kernel, `k` included, must be
//! constant-initialized. The application loads every kernel in its folder, and calls only the
//! ones whose instruction set the processor supports. Dynamic initialization runs at load time, so
//! it would execute the instructions of a kernel the processor cannot run.
//!
//! @param k Object of type jsn::kernel with static storage duration
//!
//! @groupheader{Example}
//! @include doc/kernel/gain.cpp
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
