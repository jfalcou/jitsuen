//======================================================================================================================
/*
  SPDX-FileCopyrightText: JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <jitsuen/jitsuen.hpp>

#include <iostream>

static_assert(jsn::version_type {0, 9} < jsn::version_type {1, 0});
static_assert(jsn::version_type {1, 2} == jsn::version_type {1, 2});
static_assert(jsn::version >= jsn::version_type {0, 1});

int main() { std::cout << "jitsuen " << jsn::version.major << '.' << jsn::version.minor << "\n"; }
