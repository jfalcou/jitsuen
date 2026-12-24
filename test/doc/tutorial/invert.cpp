//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [process]
#include <jitsuen/kernel.hpp>

#include <cstdint>

namespace
{
  void invert(jsn::frame const* in, jsn::frame* out, jsn::param const* params)
  {
    auto const amount = params[ 0 ].value;

    for(int y = 0; y < in->height; ++y)
    {
      auto const* src = in->pixels + y * in->stride;
      auto*       dst = out->pixels + y * out->stride;

      for(int x = 0; x < in->width; ++x)
      {
        for(int c = 0; c < 3; ++c)
        {
          auto const value = src[ 4 * x + c ];
          dst[ 4 * x + c ] = static_cast<std::uint8_t>(value + amount * (255 - 2 * value));
        }

        dst[ 4 * x + 3 ] = src[ 4 * x + 3 ];
      }
    }
  }
}
//! [process]

//! [description]
namespace
{
  constexpr jsn::param invert_params[] = {
      {"amount", 0., 1., 1.}
  };
  constexpr jsn::kernel invert_kernel =
      {jsn::interface_version, "invert", JSN_ISA, 1, invert_params, 1, invert};
}
//! [description]

//! [export]
JSN_KERNEL(invert_kernel)
//! [export]

//! [call]
#define TTS_MAIN
#include <tts/tts.hpp>

#include <array>

TTS_CASE("The invert kernel replaces each color channel with its complement")
{
  std::array<std::uint8_t, 8> source = {10, 20, 30, 255, 200, 150, 100, 128};
  std::array<std::uint8_t, 8> result = {};

  jsn::frame                  in {.pixels = source.data(), .width = 2, .height = 1, .stride = 8};
  jsn::frame                  out {.pixels = result.data(), .width = 2, .height = 1, .stride = 8};
  jsn::param                  params[] = {
      {"amount", 0., 1., 1.}
  };

  jsn_describe()->process(&in, &out, params);

  TTS_EXPECT((result == std::array<std::uint8_t, 8> {245, 235, 225, 255, 55, 105, 155, 128}));
};
//! [call]
