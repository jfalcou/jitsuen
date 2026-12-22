//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include "bilateral.hpp"

#include <cstddef>
#include <eve/eve.hpp>
#include <eve/module/math.hpp>
#include <span>

namespace bilateral
{
  template<typename Exp>
  void filter_simd(std::span<float const> in, std::span<float> out, settings with, Exp eve_exp)
  {
    using wide     = eve::wide<float>;

    int const n    = static_cast<int>(in.size());
    int const size = static_cast<int>(wide::size());
    int const last = (n - with.radius) - size;
    int       i    = with.radius;

    for(; i <= last; i += size)
    {
      wide const img_i {&in[ static_cast<std::size_t>(i) ]};
      wide       sum {0.0F};
      wide       weight_sum {0.0F};

      for(int j = -with.radius; j <= with.radius; ++j)
      {
        float const spatial_diff = static_cast<float>(j * j);
        wide const  val_j {&in[ static_cast<std::size_t>(i + j) ]};
        wide const  intensity_diff = (img_i - val_j) * (img_i - val_j);
        wide const  weight  = eve_exp(-(spatial_diff / with.var_s + intensity_diff / with.var_i));

        sum                += val_j * weight;
        weight_sum         += weight;
      }

      eve::store(sum / weight_sum, &out[ static_cast<std::size_t>(i) ]);
    }

    if(i < n - with.radius)
    {
      auto const tail = static_cast<std::size_t>(i - with.radius);
      filter_scalar(in.subspan(tail), out.subspan(tail), with, eve_exp);
    }
  }
}
