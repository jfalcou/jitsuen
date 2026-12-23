//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <jitsuen/loader.hpp>
#include <tts/tts.hpp>

#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>

namespace
{
  std::filesystem::path fixture(std::string const& name)
  {
    return std::filesystem::path {JSN_FIXTURE_DIRECTORY} / (name + JSN_FIXTURE_SUFFIX);
  }
}

TTS_CASE("A kernel is loaded from its file and called through its description")
{
  jsn::library loaded {fixture("valid")};

  TTS_EXPECT(loaded.status() == jsn::load_status::loaded);
  TTS_EXPECT(static_cast<bool>(loaded));
  TTS_EXPECT(loaded.description() != nullptr);

  auto const* description = loaded.description();
  TTS_EQUAL(std::string_view {description->name}, std::string_view {"fill"});
  TTS_EQUAL(description->inputs, 0);

  std::array<std::uint8_t, 8> result = {};
  jsn::frame                  out {result.data(), 2, 1, 8};
  jsn::param                  params[] = {
      {"value", 0., 255., 7.}
  };

  description->process(nullptr, &out, params);

  TTS_EXPECT((result == std::array<std::uint8_t, 8> {7, 7, 7, 7, 7, 7, 7, 7}));
};

TTS_CASE("jsn::library::status returns no_library for a missing file")
{
  jsn::library missing {fixture("missing")};

  TTS_EXPECT(missing.status() == jsn::load_status::no_library);
  TTS_EXPECT_NOT(static_cast<bool>(missing));
  TTS_EXPECT(missing.description() == nullptr);
};

TTS_CASE("A library without jsn_describe has no description")
{
  jsn::library silent {fixture("silent")};

  TTS_EXPECT(silent.status() == jsn::load_status::no_description);
  TTS_EXPECT(silent.description() == nullptr);
};

TTS_CASE("A kernel of another interface version is refused")
{
  jsn::library outdated {fixture("outdated")};

  TTS_EXPECT(outdated.status() == jsn::load_status::wrong_version);
  TTS_EXPECT(outdated.description() == nullptr);
};

TTS_CASE("A move leaves its source without a kernel")
{
  jsn::library source {fixture("valid")};
  jsn::library target {std::move(source)};

  TTS_EXPECT(source.status() == jsn::load_status::no_library);
  TTS_EXPECT(source.description() == nullptr);
  TTS_EXPECT(target.status() == jsn::load_status::loaded);

  jsn::library assigned {fixture("outdated")};
  assigned = std::move(target);

  TTS_EXPECT(target.status() == jsn::load_status::no_library);
  TTS_EXPECT(assigned.status() == jsn::load_status::loaded);
  TTS_EQUAL(std::string_view {assigned.description()->name}, std::string_view {"fill"});
};

TTS_CASE("jsn::library resolves a relative path against the current directory")
{
  auto const previous = std::filesystem::current_path();
  std::filesystem::current_path(fixture("valid").parent_path());

  jsn::library relative {fixture("valid").filename()};

  std::filesystem::current_path(previous);

  TTS_EXPECT(relative.status() == jsn::load_status::loaded);
};
