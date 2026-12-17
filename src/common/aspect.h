#pragma once
#include <algorithm>
#include <atomic>
#include <cstdint>

#include "app/app.h"
#include "common/options.h"

namespace game {

// Base widescreen design aspect (16:9), matching SpeedBreaker-Carbon's Hor+ / Vert+ model.
inline constexpr float kBaseWideAspect = 16.0f / 9.0f;
inline constexpr float kTallMinAspect = 4.0f / 3.0f;
inline constexpr float kAspectMargin = 1.005f;

// the aspect ratio setting: saved as the ratio in hundredths, 0 the whole screen
struct AspectChoice {
    uint32_t code;
    float ratio;
    const char* name;
};
inline constexpr AspectChoice kAspects[] = {
    {100, 1.0f, "1:1"},          {125, 5.0f / 4.0f, "5:4"},     {133, 4.0f / 3.0f, "4:3"},
    {150, 3.0f / 2.0f, "3:2"},   {160, 16.0f / 10.0f, "16:10"}, {178, 16.0f / 9.0f, "16:9"},
    {200, 18.0f / 9.0f, "18:9"}, {217, 19.5f / 9.0f, "19.5:9"}, {222, 20.0f / 9.0f, "20:9"},
    {233, 21.0f / 9.0f, "21:9"}, {0, 0.0f, "FULL SCREEN"},
};

// Live window / swapchain dimensions (updated on window creation, resize, and swapchain recreate)
inline std::atomic<uint32_t> g_window_w{0};
inline std::atomic<uint32_t> g_window_h{0};

inline void SetWindowSize(uint32_t w, uint32_t h) {
    if (w && h) {
        g_window_w.store(w, std::memory_order_relaxed);
        g_window_h.store(h, std::memory_order_relaxed);
    }
}

// the screen's shape, 4:3 at the narrowest (tracks live desktop window resizes too)
inline float ScreenAspect() {
    uint32_t w = g_window_w.load(std::memory_order_relaxed);
    uint32_t h = g_window_h.load(std::memory_order_relaxed);
    if (w && h) {
        return std::max(float(w) / float(h), kTallMinAspect);
    }
    // fallback before the window is created
    static std::atomic<uint64_t> key{~0ull};
    static std::atomic<float> aspect{kBaseWideAspect};
    const app::Settings& s = app::Get();
    uint64_t k = uint64_t(s.width) << 32 | s.height;
    if (key.exchange(k) != k) {
        app::Mode m = app::Output();
        aspect = std::max(float(m.width) / std::max(m.height, 1u), kTallMinAspect);
    }
    return aspect;
}

// the output's shape: the frame is shown that wide, letterboxed on the screen when it is not the screen's
inline float Aspect() {
    uint32_t code = Opt().aspect_ratio;
    for (const AspectChoice& a : kAspects)
        if (a.code == code && a.ratio > 0) return a.ratio;
    return ScreenAspect();
}

// SpeedBreaker-Carbon Hor+ & Vert+ view scales relative to 16:9:
// - Hor+ (wider than 16:9): scaleX = (16/9) / aspect, scaleY = 1.0 (widens horizontal FOV, keeps vertical)
// - Vert+ (narrower than 16:9, down to 4:3): scaleX = 1.0, scaleY = aspect / (16/9) (grows vertical FOV, keeps horizontal)
// - 16:9: scaleX = 1.0, scaleY = 1.0
struct AspectScale {
    float x = 1.0f;
    float y = 1.0f;
};

inline AspectScale ViewAspectScale() {
    const float aspect = Aspect();
    if (aspect > kBaseWideAspect * kAspectMargin) {
        return {std::clamp(kBaseWideAspect / aspect, 0.1f, 1.0f), 1.0f};
    }
    if (aspect < kBaseWideAspect / kAspectMargin) {
        const float clamped = std::max(aspect, kTallMinAspect);
        return {1.0f, std::clamp(clamped / kBaseWideAspect, 0.5f, 1.0f)};
    }
    return {1.0f, 1.0f};
}

}  // namespace game
