//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "kernels.hpp"
#include "pipeline.hpp"
#include "sdl.hpp"
#include "source.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <numeric>
#include <string_view>
#include <vector>

namespace
{
  namespace app = jsn::app;

  struct options
  {
    std::filesystem::path kernels;
    char const*           image;
    char const*           shot;
    char const*           kernel;
    int                   camera;
    int                   format;
    bool                  valid;
  };

  options parse(int argc, char** argv)
  {
    options read {{}, nullptr, nullptr, nullptr, -1, -1, true};

    for(int i = 1; i < argc; ++i)
    {
      std::string_view const argument {argv[ i ]};

      if(argument == "--kernels" && i + 1 < argc) read.kernels = argv[ ++i ];
      else if(argument == "--shot" && i + 1 < argc) read.shot = argv[ ++i ];
      else if(argument == "--kernel" && i + 1 < argc) read.kernel = argv[ ++i ];
      else if(argument == "--camera" && i + 1 < argc) read.camera = std::atoi(argv[ ++i ]);
      else if(argument == "--format" && i + 1 < argc) read.format = std::atoi(argv[ ++i ]);
      else if(argument.starts_with("--")) read.valid = false;
      else read.image = argv[ i ];
    }

    return read;
  }

  struct timings
  {
    std::array<float, 120> samples = {};
    int                    next    = 0;
    int                    count   = 0;

    void                   record(double milliseconds)
    {
      samples[ static_cast<std::size_t>(next) ] = static_cast<float>(milliseconds);
      next                                      = (next + 1) % static_cast<int>(samples.size());
      count = std::min(count + 1, static_cast<int>(samples.size()));
    }

    double mean() const
    {
      if(count == 0) return 0.;
      return std::accumulate(samples.begin(), samples.begin() + count, 0.) / count;
    }
  };

  struct selection
  {
    int                     current = -1;
    std::vector<jsn::param> values  = {};
    std::vector<jsn::param> kept    = {};
    timings                 history = {};
    timings                 cycles  = {};

    void                    select(app::catalog const& found, int index)
    {
      auto const same = [](jsn::param const& one, jsn::param const& other)
      { return std::string_view {one.name} == other.name; };

      for(auto const& value: values)
      {
        auto const known =
            std::ranges::find_if(kept, [ & ](auto const& k) { return same(k, value); });
        if(known == kept.end()) kept.push_back(value);
        else known->value = value.value;
      }

      current = index;
      history = {};
      cycles  = {};
      values.clear();

      if(index < 0) return;

      auto const* described = found.kernels[ static_cast<std::size_t>(index) ].code.description();
      values.assign(described->params, described->params + described->count);

      for(auto& value: values)
      {
        auto const known =
            std::ranges::find_if(kept, [ & ](auto const& k) { return same(k, value); });
        if(known != kept.end()) value.value = std::clamp(known->value, value.min, value.max);
      }
    }
  };

  int first_callable(app::catalog const& found, std::string_view name)
  {
    for(std::size_t i = 0; i < found.kernels.size(); ++i)
    {
      auto const& candidate = found.kernels[ i ];
      if(candidate.callable && name == candidate.code.description()->name)
        return static_cast<int>(i);
    }

    return -1;
  }

  void kernel_menu(app::catalog& found, selection& chosen)
  {
    auto const current_name = [ & ]() -> std::string_view
    {
      if(chosen.current < 0) return "none";
      return found.kernels[ static_cast<std::size_t>(chosen.current) ].code.description()->name;
    }();

    ImGui::SeparatorText("Kernel");

    if(ImGui::BeginCombo("##kernel", current_name.data()))
    {
      if(ImGui::Selectable("none", chosen.current < 0)) chosen.select(found, -1);

      std::string_view previous;
      for(auto const& candidate: found.kernels)
      {
        std::string_view const name {candidate.code.description()->name};
        if(name == previous) continue;
        previous = name;

        if(ImGui::Selectable(name.data(), name == current_name))
          chosen.select(found, first_callable(found, name));
      }

      ImGui::EndCombo();
    }

    if(chosen.current < 0) return;

    for(std::size_t i = 0; i < found.kernels.size(); ++i)
    {
      auto const& variant = found.kernels[ i ];
      if(current_name != variant.code.description()->name) continue;

      ImGui::PushID(static_cast<int>(i));
      ImGui::BeginDisabled(!variant.callable);
      if(ImGui::RadioButton(variant.code.description()->isa, static_cast<int>(i) == chosen.current))
        chosen.select(found, static_cast<int>(i));
      ImGui::EndDisabled();
      ImGui::SameLine();

      if(!variant.callable) ImGui::TextDisabled("not on this processor");
      else if(variant.cycles > 0.)
        ImGui::TextDisabled("%.3f ms --- %.2f cycles/pixel", variant.mean, variant.cycles);
      else if(variant.mean > 0.) ImGui::TextDisabled("%.3f ms", variant.mean);
      else ImGui::TextDisabled("not run");

      ImGui::PopID();
    }

    for(auto& value: chosen.values)
      ImGui::SliderScalar(
          value.name, ImGuiDataType_Double, &value.value, &value.min, &value.max, "%.3f");
  }

  void plot(char const* label, timings const& history, float scale)
  {
    auto const offset =
        history.count == static_cast<int>(history.samples.size()) ? history.next : 0;
    auto const peak =
        *std::max_element(history.samples.begin(), history.samples.begin() + history.count);

    ImGui::PlotLines(label,
                     history.samples.data(),
                     history.count,
                     offset,
                     nullptr,
                     0.F,
                     peak,
                     ImVec2 {280.F * scale, 60.F * scale});
  }

  void timing_panel(timings const& history, timings const& cycles, float scale)
  {
    auto const mean = history.mean();
    if(mean <= 0.) return;

    ImGui::SeparatorText("Timing");
    ImGui::Text("%.3f ms/frame --- %.1f FPS", mean, 1000. / mean);
    plot("##history", history, scale);

    if(cycles.mean() <= 0.) return;

    ImGui::Text("%.2f cycles/pixel", cycles.mean());
    plot("##cycles", cycles, scale);
  }

  void refused_panel(app::catalog const& found, std::filesystem::path const& folder)
  {
    if(found.kernels.empty()) ImGui::Text("no kernel in %s", folder.string().c_str());

    if(found.refused.empty() || !ImGui::CollapsingHeader("Refused files")) return;

    for(auto const& file: found.refused)
      ImGui::BulletText("%s: %s", file.file.c_str(), app::reason(file.status));
  }

  void SDLCALL image_picked(void*, char const* const* files, int)
  {
    if(files && !files[ 0 ]) return;

    SDL_Event picked {};
    picked.type       = SDL_EVENT_USER;
    picked.user.code  = files ? 1 : 0;
    picked.user.data1 = SDL_strdup(files ? files[ 0 ] : SDL_GetError());
    SDL_PushEvent(&picked);
  }

  int fail(char const* step)
  {
    SDL_Log("%s: %s", step, SDL_GetError());
    return 1;
  }
}

int main(int argc, char** argv)
{
  auto asked = parse(argc, argv);

  if(!asked.valid)
  {
    SDL_Log("usage: jitsuen [--kernels <folder>] [--kernel <name>] [--camera <index> [--format "
            "<index>]] "
            "[--shot <png file>] [<image file>]");
    return 1;
  }

  if(!SDL_Init(SDL_INIT_VIDEO)) return fail("SDL_Init");
  std::atexit(SDL_Quit);
  if(!SDL_InitSubSystem(SDL_INIT_CAMERA)) SDL_Log("no camera: %s", SDL_GetError());

  if(asked.kernels.empty())
    if(auto const* base = SDL_GetBasePath())
      asked.kernels = std::filesystem::path {base} / "kernels";

  app::source from {asked.image ? app::image(asked.image) : app::pattern(1280, 720),
                    asked.image ? app::file_name(asked.image) : "generated frame"};
  if(!from.still) return fail(from.name.c_str());

  if(asked.camera >= 0)
  {
    int         count = 0;
    auto* const ids   = SDL_GetCameras(&count);
    auto const  id    = ids && asked.camera < count ? ids[ asked.camera ] : 0;
    SDL_free(ids);

    if(!id)
    {
      SDL_Log("no camera of index %d among %d", asked.camera, count);
      return 1;
    }

    int         formats = 0;
    auto* const specs   = SDL_GetCameraSupportedFormats(id, &formats);
    auto const  listed  = specs && asked.format >= 0 && asked.format < formats;

    if(asked.format >= 0 && !listed)
      SDL_Log("no format of index %d among %d", asked.format, formats);
    else from.choose(id, listed ? specs[ asked.format ] : nullptr);

    SDL_free(specs);
    if(asked.format >= 0 && !listed) return 1;
  }

  auto scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
  if(scale <= 0.F) scale = 1.F;

  app::window const window {SDL_CreateWindow("JITSUEN - Just In Time For The Show",
                                             static_cast<int>(1280 * scale),
                                             static_cast<int>(720 * scale),
                                             SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY)};
  if(!window) return fail("SDL_CreateWindow");

  app::renderer const renderer {SDL_CreateRenderer(window.get(), nullptr)};
  if(!renderer) return fail("SDL_CreateRenderer");
  SDL_SetRenderVSync(renderer.get(), 1);

  app::texture texture;

  auto         found = app::scan(asked.kernels);
  selection    chosen;
  if(asked.kernel) chosen.select(found, first_callable(found, asked.kernel));

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGui::GetIO().IniFilename = nullptr;
  ImGui::StyleColorsDark();
  ImGui::GetStyle().FontSizeBase = 18.F;
  ImGui::GetStyle().ScaleAllSizes(scale);
  ImGui::GetStyle().FontScaleDpi = scale;
  ImGui_ImplSDL3_InitForSDLRenderer(window.get(), renderer.get());
  ImGui_ImplSDLRenderer3_Init(renderer.get());

  auto const upload = [ & ](SDL_Surface const& shown)
  {
    float width  = 0.F;
    float height = 0.F;
    if(texture) SDL_GetTextureSize(texture.get(), &width, &height);

    if(static_cast<int>(width) != shown.w || static_cast<int>(height) != shown.h)
    {
      texture.reset(SDL_CreateTexture(
          renderer.get(), SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, shown.w, shown.h));
      if(texture) SDL_SetTextureBlendMode(texture.get(), SDL_BLENDMODE_NONE);
    }

    if(texture) SDL_UpdateTexture(texture.get(), nullptr, shown.pixels, shown.pitch);
  };

  app::pipeline engine;
  bool          done     = false;
  bool          saved    = true;
  bool          computed = false;
  int           rendered = 0;
  int           seen_w   = 0;
  int           seen_h   = 0;
  auto const    started  = SDL_GetTicks();

  while(!done)
  {
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      ImGui_ImplSDL3_ProcessEvent(&event);
      if(event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
        done = true;

      if(event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
        done = !ImGui::GetIO().WantTextInput;

      if(event.type == SDL_EVENT_USER)
      {
        auto* const text = static_cast<char*>(event.user.data1);

        if(event.user.code) from.opening = text;
        else
        {
          SDL_Log("file dialog: %s", text);
          from.problem = "no file dialog on this system";
          from.typed   = true;
        }

        SDL_free(text);
      }
    }

    from.update();
    auto const input = from.frame();

    if(input->w != seen_w || input->h != seen_h)
    {
      seen_w         = input->w;
      seen_h         = input->h;
      chosen.history = {};
      chosen.cycles  = {};
      for(auto& kernel: found.kernels) kernel.mean = kernel.cycles = 0.;
    }

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2 {16.F * scale, 16.F * scale}, ImGuiCond_FirstUseEver);
    ImGui::Begin("JITSUEN", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    if(app::source_menu(from))
    {
      static constexpr SDL_DialogFileFilter images[] = {
          {"PNG and BMP images", "png;bmp"}
      };
      SDL_ShowOpenFileDialog(image_picked, nullptr, window.get(), images, 1, nullptr, false);
    }
    ImGui::Text("%d x %d", input->w, input->h);
    kernel_menu(found, chosen);
    timing_panel(chosen.history, chosen.cycles, scale);
    refused_panel(found, asked.kernels);
    ImGui::End();
    ImGui::Render();

    engine.feed(input, from.flip());

    auto const  oriented = engine.oriented();
    auto const& shown    = oriented ? *oriented : *input;

    if(chosen.current < 0)
    {
      engine.configure(nullptr, -1, {});
      computed = false;
      upload(shown);
    }
    else
    {
      auto& kernel = found.kernels[ static_cast<std::size_t>(chosen.current) ];
      engine.configure(kernel.code.description(), chosen.current, chosen.values);

      engine.collect(
          [ & ](SDL_Surface& made, int index, double milliseconds, double cycles_per_pixel)
          {
            upload(made);
            computed = true;
            if(index != chosen.current || made.w != input->w || made.h != input->h) return;

            chosen.history.record(milliseconds);
            chosen.cycles.record(cycles_per_pixel);
            kernel.mean   = chosen.history.mean();
            kernel.cycles = chosen.cycles.mean();
          });

      if(!computed) upload(shown);
    }

    if(!texture) return fail("SDL_CreateTexture");

    int   width   = 0;
    int   height  = 0;
    float shown_w = 0.F;
    float shown_h = 0.F;
    SDL_GetRenderOutputSize(renderer.get(), &width, &height);
    SDL_GetTextureSize(texture.get(), &shown_w, &shown_h);

    auto const zoom =
        std::min(static_cast<float>(width) / shown_w, static_cast<float>(height) / shown_h);
    SDL_FRect const area {(static_cast<float>(width) - shown_w * zoom) / 2.F,
                          (static_cast<float>(height) - shown_h * zoom) / 2.F,
                          shown_w * zoom,
                          shown_h * zoom};

    SDL_SetRenderDrawColor(renderer.get(), 24, 24, 24, 255);
    SDL_RenderClear(renderer.get());
    SDL_RenderTexture(renderer.get(), texture.get(), nullptr, &area);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer.get());

    if(asked.shot)
    {
      if((!from.wanted || from.live) && (chosen.current < 0 || computed)) ++rendered;

      if(rendered == 3)
      {
        app::surface const grabbed {SDL_RenderReadPixels(renderer.get(), nullptr)};
        saved = grabbed && SDL_SavePNG(grabbed.get(), asked.shot);
        done  = true;
      }
      else if(asked.camera >= 0 && !from.wanted)
      {
        SDL_SetError("the camera does not open");
        saved = false;
        done  = true;
      }
      else if(from.wanted && SDL_GetTicks() - started > 15000)
      {
        SDL_SetError("no frame of the camera in fifteen seconds");
        saved = false;
        done  = true;
      }
    }

    SDL_RenderPresent(renderer.get());
  }

  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  return saved ? 0 : fail("--shot");
}
