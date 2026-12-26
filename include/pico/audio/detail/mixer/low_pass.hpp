#pragma once

#include <pico/audio/detail/mixer/audio_frame.hpp>

#include <cstddef>

namespace pico::detail
{

class LowPass
{
public:
    static constexpr float OPEN = 1.0f;

    void reset() noexcept { *this = {}; }

    [[nodiscard]] AudioFrame filter(const AudioFrame& input, float openness) noexcept
    {
        if (openness >= OPEN)
        {
            first_ = input;
            second_ = input;
            return input;
        }
        for (std::size_t channel = 0; channel < input.size(); ++channel)
        {
            first_[channel] += (input[channel] - first_[channel]) * openness;
            second_[channel] += (first_[channel] - second_[channel]) * openness;
        }
        return second_;
    }

private:
    AudioFrame first_{};
    AudioFrame second_{};
};

}
