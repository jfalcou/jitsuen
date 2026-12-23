//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include "sdl.hpp"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstring>
#include <imgui.h>
#include <string>
#include <string_view>
#include <utility>

namespace jsn::app
{
  using camera = handle<SDL_Camera, SDL_CloseCamera>;

  inline bool is_uniform(SDL_Surface const& pixels)
  {
    auto const* first = static_cast<std::uint8_t const*>(pixels.pixels);

    for(int j = 0; j < 16; ++j)
      for(int i = 0; i < 16; ++i)
      {
        auto const* sample = first + (j * pixels.h / 16) * pixels.pitch + 4 * (i * pixels.w / 16);
        if(std::memcmp(sample, first, 3) != 0) return false;
      }

    return true;
  }

  inline std::string describe(SDL_CameraSpec const& format)
  {
    std::string_view name {SDL_GetPixelFormatName(format.format)};
    if(name.starts_with("SDL_PIXELFORMAT_")) name.remove_prefix(16);

    auto const rate =
        format.framerate_denominator
            ? static_cast<double>(format.framerate_numerator) / format.framerate_denominator
            : 0.;

    char text[ 64 ];
    std::snprintf(text,
                  sizeof text,
                  "%d x %d %.*s %.0f fps",
                  format.width,
                  format.height,
                  static_cast<int>(name.size()),
                  name.data(),
                  rate);
    return text;
  }

  inline std::string file_name(std::string const& file)
  {
    auto const cut = file.find_last_of("/\\");
    return cut == std::string::npos ? file : file.substr(cut + 1);
  }

  struct source
  {
    shared_surface still;
    std::string    name;
    std::string    problem     = {};
    std::string    opening     = {};
    bool           typed       = false;
    char           path[ 512 ] = {};
    shared_surface live        = nullptr;
    camera         device      = nullptr;
    SDL_CameraID   wanted      = 0;
    std::string    label       = {};
    bool           specified   = false;
    SDL_CameraSpec format      = {};
    Uint64         retry_at    = 0;
    Uint64         last        = 0;
    double         rate        = 0.;
    int            uniform     = 0;
    int            retries     = 0;
    bool           asked       = false;
    SDL_CameraID   next        = 0;
    bool           next_set    = false;
    SDL_CameraSpec next_spec   = {};
    bool           mirror      = false;
    bool           upside_down = false;

    shared_surface frame() const noexcept { return live ? live : still; }

    int            flip() const noexcept
    {
      return (mirror ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE) |
             (upside_down ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
    }

    void close()
    {
      if(device) retry_at = SDL_GetTicks() + 2000;
      device.reset();
      live.reset();
      last    = 0;
      rate    = 0.;
      uniform = 0;
    }

    void choose(SDL_CameraID id, SDL_CameraSpec const* spec)
    {
      asked    = true;
      next     = id;
      next_set = spec != nullptr;
      if(spec) next_spec = *spec;
    }

    void load(std::string const& file)
    {
      auto read = image(file.c_str());

      if(!read)
      {
        problem = SDL_GetError();
        return;
      }

      still = std::move(read);
      name  = file_name(file);
      problem.clear();
      choose(0, nullptr);
    }

    void change()
    {
      close();
      asked             = false;
      wanted            = next;
      specified         = next_set;
      format            = next_spec;
      retries           = 0;

      auto const* named = wanted ? SDL_GetCameraName(wanted) : nullptr;
      label             = named ? named : "camera";
    }

    void find_again()
    {
      if(SDL_GetCameraName(wanted)) return;

      int         count = 0;
      auto* const ids   = SDL_GetCameras(&count);

      for(int i = 0; ids && i < count; ++i)
        if(auto const* named = SDL_GetCameraName(ids[ i ]); named && label == named)
          wanted = ids[ i ];

      SDL_free(ids);
    }

    void update()
    {
      if(!opening.empty()) load(std::exchange(opening, {}));
      if(asked) change();
      if(!wanted) return;

      if(!device)
      {
        if(SDL_GetTicks() < retry_at) return;

        find_again();
        device.reset(SDL_OpenCamera(wanted, specified ? &format : nullptr));

        if(!device)
        {
          SDL_Log("%s: %s", label.c_str(), SDL_GetError());
          retry_at = SDL_GetTicks() + 2000;
          if(++retries > 3) wanted = 0;
          return;
        }
      }

      auto* const raw = SDL_AcquireCameraFrame(device.get(), nullptr);
      if(!raw) return;

      surface converted {SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32)};
      SDL_ReleaseCameraFrame(device.get(), raw);
      if(!converted) return;

      if(retries < 3 && is_uniform(*converted))
      {
        if(++uniform < 5) return;

        SDL_Log("%s: uniform frames, opened again in two seconds", label.c_str());
        auto const tried = retries + 1;
        close();
        retries = tried;
        return;
      }

      auto const now = SDL_GetTicksNS();
      if(last)
      {
        auto const instant = 1e9 / static_cast<double>(now - last);
        rate               = rate > 0. ? 0.9 * rate + 0.1 * instant : instant;
      }

      last    = now;
      uniform = 0;
      live    = std::move(converted);
    }
  };

  inline bool source_menu(source& from)
  {
    auto const name_of = [](SDL_CameraID id)
    {
      auto const* name = SDL_GetCameraName(id);
      return name ? name : "camera";
    };

    ImGui::SeparatorText("Source");

    if(ImGui::BeginCombo("##source", from.wanted ? from.label.c_str() : from.name.c_str()))
    {
      if(ImGui::Selectable(from.name.c_str(), !from.wanted)) from.choose(0, nullptr);

      int         count = 0;
      auto* const ids   = SDL_GetCameras(&count);

      for(int i = 0; ids && i < count; ++i)
      {
        ImGui::PushID(i);
        if(ImGui::Selectable(name_of(ids[ i ]), ids[ i ] == from.wanted))
          from.choose(ids[ i ], nullptr);
        ImGui::PopID();
      }

      SDL_free(ids);
      ImGui::EndCombo();
    }

    ImGui::SameLine();
    auto const load = ImGui::Button("Load an image");
    if(!from.problem.empty()) ImGui::TextWrapped("%s", from.problem.c_str());

    if(from.typed)
    {
      auto const entered = ImGui::InputTextWithHint("##path",
                                                    "path of a PNG or BMP file",
                                                    from.path,
                                                    sizeof from.path,
                                                    ImGuiInputTextFlags_EnterReturnsTrue);
      if(entered) from.opening = from.path;
    }

    ImGui::Checkbox("Flip horizontally", &from.mirror);
    ImGui::SameLine();
    ImGui::Checkbox("Flip vertically", &from.upside_down);

    if(!from.wanted) return load;

    SDL_CameraSpec opened = {};
    auto const     known  = from.device && SDL_GetCameraFormat(from.device.get(), &opened);

    if(ImGui::BeginCombo("##format", known ? describe(opened).c_str() : "opening"))
    {
      int         count   = 0;
      auto* const formats = SDL_GetCameraSupportedFormats(from.wanted, &count);

      for(int i = 0; formats && i < count; ++i)
      {
        ImGui::PushID(i);
        if(ImGui::Selectable(describe(*formats[ i ]).c_str()))
          from.choose(from.wanted, formats[ i ]);
        ImGui::PopID();
      }

      SDL_free(formats);
      ImGui::EndCombo();
    }

    if(!from.live) ImGui::TextDisabled("waiting for a frame");
    else if(from.rate > 0.) ImGui::Text("%.1f FPS", from.rate);

    return load;
  }
}
