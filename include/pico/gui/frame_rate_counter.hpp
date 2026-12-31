#pragma once

#include <pico/core/api.hpp>

namespace pico::gui
{

struct FrameRateCounter
{
    float shown_fps = 0.0f;
    float drawn_fps = 0.0f;
    bool has_generated_frames = false;
};

PICO_API void frame_rate_counter(const FrameRateCounter& counter);

}
