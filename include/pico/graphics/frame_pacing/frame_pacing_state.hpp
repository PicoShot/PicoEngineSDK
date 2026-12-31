#pragma once

#include <pico/graphics/frame_pacing/displayed_frame_rate.hpp>
#include <pico/graphics/frame_pacing/frame_pacer.hpp>
#include <pico/graphics/frame_pacing/generated_frame_need.hpp>

namespace pico::detail
{

struct FramePacingState
{
    FramePacer pacer;
    GeneratedFrameNeed generated_frames;
    DisplayedFrameRate displayed_frames;
};

}
