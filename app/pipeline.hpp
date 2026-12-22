//======================================================================================================================
/*
  JITSUEN - Just In Time For The Show
  Copyright : JITSUEN Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once
#pragma once

#include "sdl.hpp"

#include <jitsuen/kernel.hpp>

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#endif

namespace jsn::app
{
  inline std::uint64_t cycles() noexcept
  {
#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
    return __rdtsc();
#else
    return 0;
#endif
  }

  class pipeline
  {
  public:
    pipeline()
        : flipper_ {[ this ] { flip_frames(); }}
        , worker_ {[ this ] { run_kernel(); }}
    {
    }

    pipeline(pipeline const&)            = delete;
    pipeline& operator=(pipeline const&) = delete;

    ~pipeline()
    {
      {
        std::lock_guard const lock {guard_};
        stop_ = true;
      }

      wake_.notify_all();
      flipper_.join();
      worker_.join();
    }

    void feed(shared_surface const& frame, int flip)
    {
      {
        std::lock_guard const lock {guard_};
        if(frame == taken_ && flip == flip_) return;

        taken_ = frame;
        flip_  = flip;
        ++fed_;
      }

      wake_.notify_all();
    }

    void configure(kernel const* code, int index, std::vector<param> const& values)
    {
      {
        std::lock_guard const lock {guard_};
        code_   = code;
        index_  = index;
        values_ = values;
      }

      wake_.notify_all();
    }

    shared_surface oriented()
    {
      std::lock_guard const lock {guard_};
      return oriented_;
    }

    template<typename Use> void collect(Use use)
    {
      std::lock_guard const lock {guard_};
      if(!fresh_) return;

      fresh_ = false;
      use(*front_, made_index_, milliseconds_, cycles_per_pixel_);
    }

  private:
    void flip_frames()
    {
      std::unique_lock lock {guard_};
      std::uint64_t    seen = 0;

      for(;;)
      {
        wake_.wait(lock, [ & ] { return stop_ || fed_ != seen; });
        if(stop_) return;

        seen              = fed_;
        auto       result = taken_;
        auto const flip   = flip_;
        lock.unlock();

        if(flip)
        {
          surface copy {SDL_DuplicateSurface(result.get())};
          if(copy && SDL_FlipSurface(copy.get(), static_cast<SDL_FlipMode>(flip)))
            result = std::move(copy);
        }

        lock.lock();
        oriented_ = std::move(result);
      }
    }

    void run_kernel()
    {
      std::unique_lock lock {guard_};

      for(;;)
      {
        wake_.wait(lock, [ this ] { return stop_ || (code_ && oriented_); });
        if(stop_) return;

        auto const input  = oriented_;
        auto const code   = code_;
        auto const index  = index_;
        auto const values = values_;
        lock.unlock();

        if(!back_ || back_->w != input->w || back_->h != input->h)
          back_ = blank(input->w, input->h);

        auto milliseconds     = 0.;
        auto cycles_per_pixel = 0.;

        if(back_)
        {
          auto const in    = as_frame(*input);
          auto       out   = as_frame(*back_);
          auto const start = std::chrono::steady_clock::now();
          auto const first = cycles();
          code->process(code->inputs ? &in : nullptr, &out, values.data());
          auto const last = cycles();
          auto const stop = std::chrono::steady_clock::now();
          milliseconds    = std::chrono::duration<double, std::milli> {stop - start}.count();
          cycles_per_pixel =
              static_cast<double>(last - first) / (static_cast<double>(out.width) * out.height);
        }

        lock.lock();

        if(back_)
        {
          std::swap(back_, front_);
          made_index_       = index;
          milliseconds_     = milliseconds;
          cycles_per_pixel_ = cycles_per_pixel;
          fresh_            = true;
        }
      }
    }

    std::mutex              guard_;
    std::condition_variable wake_;
    shared_surface          taken_            = nullptr;
    int                     flip_             = SDL_FLIP_NONE;
    std::uint64_t           fed_              = 0;
    shared_surface          oriented_         = nullptr;
    kernel const*           code_             = nullptr;
    int                     index_            = -1;
    std::vector<param>      values_           = {};
    surface                 front_            = nullptr;
    surface                 back_             = nullptr;
    double                  milliseconds_     = 0.;
    double                  cycles_per_pixel_ = 0.;
    int                     made_index_       = -1;
    bool                    fresh_            = false;
    bool                    stop_             = false;
    std::thread             flipper_;
    std::thread             worker_;
  };
}
