//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/loader.hpp>

#include <iostream>

int main(int argc, char** argv)
{
  // The AVX2 build of the gain kernel, unless the command line names another file
  jsn::library gain {argc > 1 ? argv[ 1 ] : "gain_avx2.so"};

  if(gain) std::cout << gain.description()->name << " for " << gain.description()->isa << "\n";
  else std::cout << "no kernel loaded\n";
}
