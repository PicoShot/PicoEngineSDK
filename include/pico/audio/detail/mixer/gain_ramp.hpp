#pragma once

#include <pico/audio/audio_format.hpp>

#include <cstdint>

namespace pico::detail
{

class GainRamp
{
public:
    static constexpr std::uint32_t FRAMES = AUDIO_SAMPLE_RATE / 100;

    void start_at(float gain) noexcept
    {
        gain_ = gain;
        target_ = gain;
        frames_left_ = 0;
    }

    void move_to(float target) noexcept
    {
        if (target == target_)
        {
            return;
        }
        target_ = target;
        frames_left_ = FRAMES;
        step_ = (target_ - gain_) / static_cast<float>(FRAMES);
    }

    [[nodiscard]] float next() noexcept
    {
        if (frames_left_ == 0)
        {
            return gain_;
        }
        --frames_left_;
        gain_ = frames_left_ == 0 ? target_ : gain_ + step_;
        return gain_;
    }

    [[nodiscard]] bool silent() const noexcept { return frames_left_ == 0 && gain_ == 0.0f; }

private:
    float gain_ = 0.0f;
    float target_ = 0.0f;
    float step_ = 0.0f;
    std::uint32_t frames_left_ = 0;
};

}
