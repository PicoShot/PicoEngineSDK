#pragma once

#include <pico/graphics/frame_pacing/frame_load.hpp>

#include <cstdint>

namespace pico::detail
{

enum class FrameOutput : std::uint8_t
{
    EVERY_FRAME,
    PACED_FRAMES,
    PACED_AND_GENERATED_FRAMES,
};

struct FramePacingSituation
{
    FrameLoad load;
    double refresh_hz = 0.0;
    bool vsync = false;
    bool low_latency = false;
    FrameOutput output = FrameOutput::EVERY_FRAME;
};

struct FramePacingPlan
{
    std::uint32_t frames_on_gpu = 2;
    std::uint32_t frames_before_display = 2;
    double shortest_frame_seconds = 0.0;
};

[[nodiscard]] double shortest_paced_seconds(double refresh_hz) noexcept;
[[nodiscard]] FramePacingPlan plan_frame_pacing(const FramePacingSituation& situation) noexcept;

}
