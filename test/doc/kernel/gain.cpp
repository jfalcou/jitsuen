//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [kernel]
#include <jitsuen/kernel.hpp>

#include <algorithm>
#include <cstdint>

namespace
{
  void apply_gain(jsn::frame const* in, jsn::frame* out, jsn::param const* params)
  {
    auto const gain = params[ 0 ].value;

    for(int y = 0; y < in->height; ++y)
    {
      auto const* src = in->pixels + y * in->stride;
      auto*       dst = out->pixels + y * out->stride;

      for(int i = 0; i < 4 * in->width; ++i)
        dst[ i ] = static_cast<std::uint8_t>(std::min(gain * src[ i ], 255.));
    }
  }

  constexpr jsn::param gain_params[] = {
      {"gain", 0., 4., 1.}
  };
  constexpr jsn::kernel gain_kernel =
      {jsn::interface_version, "gain", JSN_ISA, 1, gain_params, 1, apply_gain};
}

JSN_KERNEL(gain_kernel)
//! [kernel]

#define TTS_MAIN
#include <tts/tts.hpp>

#include <array>

TTS_CASE("A kernel is called through its description")
{
  std::array<std::uint8_t, 8> source = {10, 20, 30, 40, 100, 150, 200, 250};
  std::array<std::uint8_t, 8> result = {};

  jsn::frame                  in {source.data(), 2, 1, 8};
  jsn::frame                  out {result.data(), 2, 1, 8};
  jsn::param                  params[] = {
      {"gain", 0., 4., 2.}
  };

  auto const* description = jsn_describe();
  description->process(&in, &out, params);

  TTS_EXPECT((result == std::array<std::uint8_t, 8> {20, 40, 60, 80, 200, 255, 255, 255}));
};
