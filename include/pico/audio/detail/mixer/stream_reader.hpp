#pragma once

#include <pico/audio/detail/mixer/audio_frame.hpp>

#include <cstddef>
#include <cstdint>

namespace pico::detail
{

class AudioStream;

class StreamReader
{
public:
    explicit StreamReader(AudioStream& stream) noexcept : stream_(&stream) {}

    [[nodiscard]] bool ready_for(std::size_t frames, double fastest_step) const noexcept;
    [[nodiscard]] AudioFrame read() const noexcept;
    void advance(double frames) noexcept;
    void finish_block() const noexcept;

    [[nodiscard]] bool at_end() const noexcept;
    [[nodiscard]] std::uint64_t frame() const noexcept;

private:
    AudioStream* stream_;
    std::uint64_t position_ = 0;
    double fraction_ = 0.0;
};

}
