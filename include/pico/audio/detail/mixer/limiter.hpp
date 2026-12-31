#pragma once

#include <pico/audio/detail/mixer/audio_frame.hpp>
#include <pico/core/api.hpp>

#include <array>
#include <cstddef>
#include <span>

namespace pico::detail
{

class PICO_API Limiter
{
public:
    static constexpr std::size_t LOOK_AHEAD_FRAMES = 64;
    static constexpr float CEILING = 0.98f;

    Limiter() noexcept;

    float process(std::span<float> output) noexcept;

private:
    void record_wanted_gain(float wanted) noexcept;
    [[nodiscard]] float next_gain(float wanted) noexcept;

    std::array<AudioFrame, LOOK_AHEAD_FRAMES> delayed_{};
    std::array<float, LOOK_AHEAD_FRAMES> wanted_gains_;
    std::array<float, LOOK_AHEAD_FRAMES> held_gains_;
    double held_sum_ = static_cast<double>(LOOK_AHEAD_FRAMES);
    float lowest_wanted_ = 1.0f;
    float released_ = 1.0f;
    std::size_t position_ = 0;
};

}
