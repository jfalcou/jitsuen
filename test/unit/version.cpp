//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/jitsuen.hpp>

#include <iostream>

int main()
{
  std::cout << "jitsuen ";
  std::cout << jsn::version << "\n";

  return jsn::version.empty() ? 1 : 0;
}
