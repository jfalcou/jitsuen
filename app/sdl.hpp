//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <jitsuen/kernel.hpp>

#include <SDL3/SDL.h>

#include <cstdint>
#include <memory>

namespace jsn::app
{
  template<auto Destroy> struct destroyer
  {
    template<typename T> void operator()(T* owned) const noexcept { Destroy(owned); }
  };

  template<typename T, auto Destroy> using handle = std::unique_ptr<T, destroyer<Destroy>>;

  using window                                    = handle<SDL_Window, SDL_DestroyWindow>;
  using renderer                                  = handle<SDL_Renderer, SDL_DestroyRenderer>;
  using texture                                   = handle<SDL_Texture, SDL_DestroyTexture>;
  using surface                                   = handle<SDL_Surface, SDL_DestroySurface>;
  using shared_surface                            = std::shared_ptr<SDL_Surface>;

  inline frame as_frame(SDL_Surface& pixels) noexcept
  {
    return {static_cast<std::uint8_t*>(pixels.pixels), pixels.w, pixels.h, pixels.pitch};
  }

  inline surface blank(int width, int height)
  {
    return surface {SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA32)};
  }

  inline surface pattern(int width, int height)
  {
    auto made = blank(width, height);
    if(!made) return made;

    auto const view = as_frame(*made);

    for(int y = 0; y < view.height; ++y)
    {
      auto* row = view.pixels + y * view.stride;

      for(int x = 0; x < view.width; ++x)
      {
        row[ 4 * x ]     = static_cast<std::uint8_t>(255 * x / view.width);
        row[ 4 * x + 1 ] = static_cast<std::uint8_t>(255 * y / view.height);
        row[ 4 * x + 2 ] = ((x / 80 + y / 80) % 2) ? 224 : 96;
        row[ 4 * x + 3 ] = 255;
      }
    }

    return made;
  }

  inline surface image(char const* file)
  {
    surface const read {SDL_LoadSurface(file)};
    if(!read) return nullptr;

    return surface {SDL_ConvertSurface(read.get(), SDL_PIXELFORMAT_RGBA32)};
  }
}
