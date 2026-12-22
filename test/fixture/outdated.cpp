//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/kernel.hpp>

namespace
{
  constexpr jsn::kernel outdated_kernel =
      {jsn::interface_version + 1, "outdated", JSN_ISA, 0, nullptr, 0, nullptr};
}

JSN_KERNEL(outdated_kernel)
