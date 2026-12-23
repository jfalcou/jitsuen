//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/kernel.hpp>

#include <cstdint>

namespace
{
  void fill(jsn::frame const*, jsn::frame* out, jsn::param const* params)
  {
    auto const value = static_cast<std::uint8_t>(params[ 0 ].value);

    for(int y = 0; y < out->height; ++y)
      for(int i = 0; i < 4 * out->width; ++i) out->pixels[ y * out->stride + i ] = value;
  }

  constexpr jsn::param fill_params[] = {
      {"value", 0., 255., 0.}
  };
  constexpr jsn::kernel fill_kernel =
      {jsn::interface_version, "fill", JSN_ISA, 0, fill_params, 1, fill};
}

JSN_KERNEL(fill_kernel)
