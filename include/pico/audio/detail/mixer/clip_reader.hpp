#pragma once

#include <pico/audio/audio_clip.hpp>
#include <pico/audio/detail/mixer/audio_frame.hpp>

#include <cstddef>
#include <cstdint>

namespace pico::detail
{

class ClipReader
{
public:
    void open(const AudioClip& clip, std::uint64_t first_frame, bool loop) noexcept;

    [[nodiscard]] bool ready_for(std::size_t, double) const noexcept { return true; }
    [[nodiscard]] AudioFrame read() const noexcept;
    void advance(double frames) noexcept;
    void finish_block() const noexcept {}

    [[nodiscard]] bool at_end() const noexcept;
    [[nodiscard]] std::uint64_t frame() const noexcept { return frame_; }

private:
    [[nodiscard]] AudioFrame stored_frame(std::int64_t frame) const noexcept;
    [[nodiscard]] AudioFrame neighbor(std::int64_t offset) const noexcept;

    const AudioClip* clip_ = nullptr;
    std::uint64_t frame_ = 0;
    double fraction_ = 0.0;
    bool loop_ = false;
    bool looped_ = false;
};

}
