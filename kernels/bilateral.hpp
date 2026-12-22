//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <jitsuen/kernel.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace bilateral
{
  inline constexpr jsn::param params[] = {
      {         "radius",   1., 16.,  5.},
      {    "sigma space",  0.5, 10.,  3.},
      {"sigma intensity", 0.02,  1., 0.2}
  };

  struct settings
  {
    int   radius;
    float var_s;
    float var_i;
  };

  template<typename Exp>
  void filter_scalar(std::span<float const> in, std::span<float> out, settings with, Exp exp_func)
  {
    int const n = static_cast<int>(in.size());

    for(int i = with.radius; i < n - with.radius; ++i)
    {
      float sum        = 0.0F;
      float weight_sum = 0.0F;

      for(int j = -with.radius; j <= with.radius; ++j)
      {
        float const spatial_diff   = static_cast<float>(j * j);
        float const val_j          = in[ static_cast<std::size_t>(i + j) ];
        float const diff           = in[ static_cast<std::size_t>(i) ] - val_j;
        float const intensity_diff = diff * diff;
        float const weight  = exp_func(-(spatial_diff / with.var_s + intensity_diff / with.var_i));

        sum                += val_j * weight;
        weight_sum         += weight;
      }

      out[ static_cast<std::size_t>(i) ] = sum / weight_sum;
    }
  }

  template<typename Filter>
  void filter_rows(jsn::frame const* in, jsn::frame* out, jsn::param const* values, Filter filter)
  {
    auto const         sigma_s = static_cast<float>(values[ 1 ].value);
    auto const         sigma_i = static_cast<float>(values[ 2 ].value);
    settings const     with {std::max(0, static_cast<int>(values[ 0 ].value)),
                             2.0F * sigma_s * sigma_s,
                             2.0F * sigma_i * sigma_i};

    auto const         width = static_cast<std::size_t>(in->width);
    std::vector<float> source(width);
    std::vector<float> result(width);

    for(int y = 0; y < in->height; ++y)
    {
      auto const* src = in->pixels + y * in->stride;
      auto*       dst = out->pixels + y * out->stride;

      for(std::size_t channel = 0; channel < 3; ++channel)
      {
        for(std::size_t x = 0; x < width; ++x)
          source[ x ] = static_cast<float>(src[ 4 * x + channel ]) / 255.0F;

        result = source;
        filter(std::span<float const> {source}, std::span<float> {result}, with);

        for(std::size_t x = 0; x < width; ++x)
          dst[ 4 * x + channel ] = static_cast<std::uint8_t>(result[ x ] * 255.0F + 0.5F);
      }

      for(std::size_t x = 0; x < width; ++x) dst[ 4 * x + 3 ] = src[ 4 * x + 3 ];
    }
  }
}
