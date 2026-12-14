//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <jitsuen/kernel.hpp>
#include <tts/tts.hpp>

#include <cstddef>
#include <type_traits>

TTS_CASE("The types of the kernel interface have a C layout")
{
  TTS_CONSTEXPR_EXPECT(std::is_standard_layout_v<jsn::frame> && std::is_trivial_v<jsn::frame>);
  TTS_CONSTEXPR_EXPECT(std::is_standard_layout_v<jsn::param> && std::is_trivial_v<jsn::param>);
  TTS_CONSTEXPR_EXPECT(std::is_standard_layout_v<jsn::kernel> && std::is_trivial_v<jsn::kernel>);
};

TTS_CASE("The version of a description is its first member")
{
  TTS_CONSTEXPR_EQUAL(offsetof(jsn::kernel, version), std::size_t {0});
};
