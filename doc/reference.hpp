//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! @defgroup jitsuen_kernels Kernel Interface
//! @brief Types and macros describing a kernel to the application
//!
//! A kernel is a shared library loaded at run time. Its source defines one object of type
//! jsn::kernel and exports it with #JSN_KERNEL.
//!
//! Every member of these types is a pointer, an integer, or a floating-point value, so a kernel and
//! the application can come from two compilers.

//! @defgroup jitsuen_interface_version interface_version
//! @ingroup jitsuen_kernels
//! @brief Kernel interface version

//! @defgroup jitsuen_jsn_isa JSN_ISA
//! @ingroup jitsuen_kernels
//! @brief Name of the instruction set a kernel is built for

//! @defgroup jitsuen_jsn_kernel JSN_KERNEL
//! @ingroup jitsuen_kernels
//! @brief Export of a kernel's description

//! @defgroup jitsuen_loader Kernel Loading
//! @brief Types loading a kernel and reporting the outcome
//!
//! An application loads a kernel from its file with jsn::library, and reads the kernel's
//! description once jsn::library::status is jsn::load_status::loaded.

//! @defgroup jitsuen_configuration Configuration
//! @brief Values that describe the library build

//! @defgroup jitsuen_version version
//! @ingroup jitsuen_configuration
//! @brief The library's major and minor version numbers

//! @defgroup jitsuen_codename codename
//! @ingroup jitsuen_configuration
//! @brief The library release name
