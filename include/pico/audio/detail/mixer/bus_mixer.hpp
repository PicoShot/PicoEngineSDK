#pragma once

#include <pico/audio/audio_format.hpp>
#include <pico/audio/detail/mixer/gain_ramp.hpp>
#include <pico/audio/detail/mixer/limiter.hpp>
#include <pico/audio/detail/mixer/mix_messages.hpp>
#include <pico/audio/detail/mixer/mix_meters.hpp>
#include <pico/audio/detail/mixer/reverb.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace pico::detail
{

class BusMixer
{
public:
    static constexpr std::size_t BLOCK_FRAMES = 256;

    BusMixer() noexcept;

    void begin_block(std::size_t sample_count) noexcept;
    [[nodiscard]] std::span<float> input_of(std::uint32_t bus) noexcept;
    [[nodiscard]] std::span<float> reverb_input() noexcept;
    void finish_block(std::span<float> output, const BusMix& mix, const ReverbSettings& reverb) noexcept;

    [[nodiscard]] MixMeters& meters() noexcept { return meters_; }

private:
    static constexpr std::size_t INPUT_COUNT = MAX_AUDIO_BUSES + 1;

    void mix_bus(std::uint32_t bus, const BusSettings& settings) noexcept;
    void add_to(std::span<float> output, std::uint32_t bus) noexcept;

    std::array<std::array<float, BLOCK_FRAMES * AUDIO_OUTPUT_CHANNELS>, INPUT_COUNT> inputs_{};
    std::array<bool, INPUT_COUNT> used_{};
    std::array<GainRamp, MAX_AUDIO_BUSES> volumes_;
    std::size_t sample_count_ = 0;
    std::array<float, BLOCK_FRAMES> reverb_input_{};
    Reverb reverb_;
    Limiter limiter_;
    MixMeters meters_;
};

}
