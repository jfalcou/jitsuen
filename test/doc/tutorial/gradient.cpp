//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN
#include <jitsuen/kernel.hpp>
#include <tts/tts.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace
{
  void gradient(jsn::frame const*, jsn::frame* out, jsn::param const* params)
  {
    auto const blue   = static_cast<std::uint8_t>(params[ 0 ].value);

    auto const last_x = std::max(out->width - 1, 1);
    auto const last_y = std::max(out->height - 1, 1);

    for(int y = 0; y < out->height; ++y)
    {
      auto* dst = out->pixels + y * out->stride;

      for(int x = 0; x < out->width; ++x)
      {
        dst[ 4 * x + 0 ] = static_cast<std::uint8_t>(255 * x / last_x);
        dst[ 4 * x + 1 ] = static_cast<std::uint8_t>(255 * y / last_y);
        dst[ 4 * x + 2 ] = blue;
        dst[ 4 * x + 3 ] = 255;
      }
    }
  }

  constexpr jsn::param gradient_params[] = {
      {"blue", 0., 255., 128.}
  };
  // No input frame: the kernel computes its frame from its parameters alone
  constexpr jsn::kernel gradient_kernel =
      {jsn::interface_version, "gradient", JSN_ISA, 0, gradient_params, 1, gradient};
}

JSN_KERNEL(gradient_kernel)

TTS_CASE("The gradient kernel draws its frame without an input frame")
{
  std::array<std::uint8_t, 16> result = {};
  jsn::frame                   out {.pixels = result.data(), .width = 2, .height = 2, .stride = 8};
  jsn::param                   params[] = {
      {"blue", 0., 255., 64.}
  };

  jsn_describe()->process(nullptr, &out, params);

  TTS_EXPECT((result == std::array<std::uint8_t, 16> {
                            0, 0, 64, 255, 255, 0, 64, 255, 0, 255, 64, 255, 255, 255, 64, 255}));
};
//! [snippet]
