#pragma once

#include <pico/audio/detail/mixer/audio_frame.hpp>
#include <pico/audio/detail/mixer/delay_line.hpp>
#include <pico/audio/detail/mixer/gain_ramp.hpp>
#include <pico/audio/detail/mixer/reverb_settings.hpp>
#include <pico/core/api.hpp>

#include <array>
#include <cstddef>
#include <span>

namespace pico::detail
{

class PICO_API Reverb
{
public:
    void add_to(std::span<float> output, std::span<const float> input, const ReverbSettings& settings) noexcept;

private:
    static constexpr std::size_t LINE_COUNT = 8;
    static constexpr std::size_t DIFFUSER_COUNT = 4;
    using LineValues = std::array<float, LINE_COUNT>;

    [[nodiscard]] bool wakes_up(std::span<const float> input, const ReverbSettings& settings) noexcept;
    void follow(const ReverbSettings& settings) noexcept;
    [[nodiscard]] float delayed_input(float sample) noexcept;
    [[nodiscard]] float diffused(float sample) noexcept;
    [[nodiscard]] AudioFrame next(float sample) noexcept;
    void clear() noexcept;

    DelayLine<16'384> pre_delay_;
    std::array<DelayLine<512>, DIFFUSER_COUNT> diffusers_;
    std::array<DelayLine<4'096>, LINE_COUNT> lines_;
    LineValues line_gains_{};
    LineValues damped_{};
    GainRamp level_;
    float input_gain_ = 0.0f;
    float damping_ = 0.0f;
    float delay_ = 0.0f;
    float target_delay_ = 0.0f;
    std::size_t quiet_frames_ = 0;
    bool awake_ = false;
};

}
