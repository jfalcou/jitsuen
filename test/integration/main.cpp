//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <iostream>

#include <jitsuen/jitsuen.hpp>

int main()
{
  std::cout << "jitsuen ";
  std::cout << jsn::version << "\n";

  return jsn::version.empty() ? 1 : 0;
}
