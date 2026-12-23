//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/kernel.hpp>

#include <cstddef>
#include <cstring>

namespace
{
  void copy(jsn::frame const* in, jsn::frame* out, jsn::param const*)
  {
    auto const bytes = 4 * static_cast<std::size_t>(in->width);

    for(int y = 0; y < in->height; ++y)
      std::memcpy(out->pixels + y * out->stride, in->pixels + y * in->stride, bytes);
  }

  constexpr jsn::kernel identity_kernel =
      {jsn::interface_version, "identity", JSN_ISA, 1, nullptr, 0, copy};
}

JSN_KERNEL(identity_kernel)
