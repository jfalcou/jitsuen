//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <jitsuen/kernel.hpp>

#include <filesystem>
#include <system_error>
#include <utility>

#if defined(_WIN32)
#if !defined(WIN32_LEAN_AND_MEAN)
#define WIN32_LEAN_AND_MEAN
#endif
#if !defined(NOMINMAX)
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

//======================================================================================================================
//! @defgroup jitsuen_loader Kernel Loading
//! @brief Types loading a kernel and reporting the outcome
//!
//! An application loads a kernel from its file with jsn::library, and reads the kernel's
//! description once jsn::library::status is jsn::load_status::loaded.
//======================================================================================================================

namespace jsn
{
  //! @ingroup jitsuen_loader
  //! @brief Outcome of loading a kernel
  enum class load_status
  {
    loaded,         //!< The kernel is loaded and its description is readable
    no_library,     //!< The system loaded no library from the file
    no_description, //!< The library has no function `jsn_describe`, or that function returned null
    wrong_version   //!< The kernel was built for another value of jsn::interface_version
  };

  //! @ingroup jitsuen_loader
  //! @brief Kernel loaded from a file
  //!
  //! A `library` loads a kernel's shared library and releases it when destroyed. The
  //! system unloads a shared library when the last `library` loaded from its file releases it. A
  //! `library` is movable and not copyable.
  //!
  //! @groupheader{Example}
  //! @include doc/loader/library.cpp
  class library
  {
  public:
    //! @brief Constructs a `library` without a kernel, whose status is jsn::load_status::no_library
    library() noexcept = default;

    //! @brief Loads a kernel from a file
    //!
    //! A relative path is resolved against the current directory. The shared library is released
    //! before the constructor returns, unless the status is jsn::load_status::loaded.
    //!
    //! @param file Path of the kernel's shared library
    explicit library(std::filesystem::path const& file)
    {
      std::error_code failure;
      auto const      path = std::filesystem::absolute(file, failure);
      if(failure) return;

      handle_ = open(path);
      if(!handle_) return;

      auto const  describe = reinterpret_cast<kernel const* (*)()>(find(handle_, "jsn_describe"));
      auto const* found    = describe ? describe() : nullptr;

      if(!found) status_ = load_status::no_description;
      else if(found->version != interface_version) status_ = load_status::wrong_version;
      else
      {
        status_      = load_status::loaded;
        description_ = found;
        return;
      }

      close(handle_);
      handle_ = nullptr;
    }

    //! @brief Takes the kernel of `other`, which is left without one
    library(library&& other) noexcept
        : handle_ {std::exchange(other.handle_, nullptr)}
        , description_ {std::exchange(other.description_, nullptr)}
        , status_ {std::exchange(other.status_, load_status::no_library)}
    {
    }

    //! @brief Releases the shared library, then takes the kernel of `other`, which is left without
    //! one
    library& operator=(library&& other) noexcept
    {
      library moved {std::move(other)};
      std::swap(handle_, moved.handle_);
      std::swap(description_, moved.description_);
      std::swap(status_, moved.status_);
      return *this;
    }

    //! @brief Releases the shared library
    ~library()
    {
      if(handle_) close(handle_);
    }

    //! @brief Outcome of the loading
    load_status   status() const noexcept { return status_; }

    //! @brief Checks whether status() is jsn::load_status::loaded
    explicit      operator bool() const noexcept { return status_ == load_status::loaded; }

    //! @brief Description of the kernel
    //!
    //! The description is valid until the system unloads the shared library.
    //!
    //! @return The description, or null when status() is not jsn::load_status::loaded
    kernel const* description() const noexcept { return description_; }

  private:
    static void* open(std::filesystem::path const& path) noexcept
    {
#if defined(_WIN32)
      return ::LoadLibraryW(path.c_str());
#else
      return ::dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
    }

    static void* find(void* handle, char const* name) noexcept
    {
#if defined(_WIN32)
      return reinterpret_cast<void*>(::GetProcAddress(static_cast<HMODULE>(handle), name));
#else
      return ::dlsym(handle, name);
#endif
    }

    static void close(void* handle) noexcept
    {
#if defined(_WIN32)
      ::FreeLibrary(static_cast<HMODULE>(handle));
#else
      ::dlclose(handle);
#endif
    }

    void*         handle_      = nullptr;
    kernel const* description_ = nullptr;
    load_status   status_      = load_status::no_library;
  };
}
