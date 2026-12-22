//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <jitsuen/loader.hpp>

#include <SDL3/SDL.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace jsn::app
{
  struct loaded_kernel
  {
    std::string file;
    library     code;
    bool        callable;
    double      mean;
    double      cycles;
  };

  struct refused_file
  {
    std::string file;
    load_status status;
  };

  struct catalog
  {
    std::vector<loaded_kernel> kernels;
    std::vector<refused_file>  refused;
  };

  inline bool runs_on_this_processor(std::string_view isa)
  {
    if(isa == "sse2") return SDL_HasSSE2();
    if(isa == "avx2") return SDL_HasAVX2();
    if(isa == "avx512") return SDL_HasAVX512F();
    return true;
  }

  inline char const* reason(load_status status)
  {
    switch(status)
    {
    case load_status::no_library: return "not a library the system loads";
    case load_status::no_description: return "no jsn_describe";
    case load_status::wrong_version: return "built for another version of the interface";
    default: return "loaded";
    }
  }

  inline catalog scan(std::filesystem::path const& folder)
  {
#if defined(_WIN32)
    constexpr std::string_view extension = ".dll";
#else
    constexpr std::string_view extension = ".so";
#endif

    catalog         found;
    std::error_code failure;

    for(auto const& item: std::filesystem::directory_iterator {folder, failure})
    {
      if(item.path().extension().string() != extension) continue;

      library code {item.path()};
      auto    file = item.path().filename().string();

      if(!code)
      {
        found.refused.push_back({std::move(file), code.status()});
        continue;
      }

      auto const callable = runs_on_this_processor(code.description()->isa);
      found.kernels.push_back({std::move(file), std::move(code), callable, 0., 0.});
    }

    auto const key = [](loaded_kernel const& k)
    {
      return std::pair {std::string_view {k.code.description()->name}, std::string_view {k.file}};
    };

    std::ranges::sort(found.kernels, {}, key);
    std::ranges::sort(found.refused, {}, &refused_file::file);

    return found;
  }
}
