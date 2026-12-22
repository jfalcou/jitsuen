//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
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
