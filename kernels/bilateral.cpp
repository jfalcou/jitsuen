//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "bilateral_simd.hpp"

#include <span>

namespace
{
  void filter(jsn::frame const* in, jsn::frame* out, jsn::param const* values)
  {
    bilateral::filter_rows(
        in,
        out,
        values,
        [](std::span<float const> row, std::span<float> to, bilateral::settings with)
        { bilateral::filter_simd(row, to, with, eve::exp); });
  }

  constexpr jsn::kernel bilateral_kernel =
      {jsn::interface_version, "bilateral", JSN_ISA, 1, bilateral::params, 3, filter};
}

JSN_KERNEL(bilateral_kernel)
