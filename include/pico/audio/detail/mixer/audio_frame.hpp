#pragma once

#include <pico/audio/audio_format.hpp>

#include <array>
#include <cstddef>

namespace pico::detail
{

using AudioFrame = std::array<float, AUDIO_OUTPUT_CHANNELS>;

struct FrameNeighbors
{
    AudioFrame before;
    AudioFrame from;
    AudioFrame to;
    AudioFrame after;
};

[[nodiscard]] inline AudioFrame interpolate(const FrameNeighbors& frames, float t) noexcept
{
    AudioFrame result;
    for (std::size_t channel = 0; channel < result.size(); ++channel)
    {
        const float before = frames.before[channel];
        const float from = frames.from[channel];
        const float to = frames.to[channel];
        const float after = frames.after[channel];
        const float slope = 0.5f * (to - before);
        const float square = before - 2.5f * from + 2.0f * to - 0.5f * after;
        const float cube = 0.5f * (after - before) + 1.5f * (from - to);
        result[channel] = ((cube * t + square) * t + slope) * t + from;
    }
    return result;
}

}
