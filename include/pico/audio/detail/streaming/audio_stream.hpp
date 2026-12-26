#pragma once

#include <pico/audio/audio_clip.hpp>
#include <pico/audio/detail/mixer/audio_frame.hpp>
#include <pico/audio/detail/streaming/opus_reader.hpp>
#include <pico/core/api.hpp>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace pico::detail
{

class PICO_API AudioStream
{
public:
    static constexpr std::uint64_t CAPACITY = 32'768;

    AudioStream(std::shared_ptr<const AudioClip> clip, std::uint64_t first_frame, bool loop);

    AudioStream(const AudioStream&) = delete;
    AudioStream& operator=(const AudioStream&) = delete;

    [[nodiscard]] bool decode_some();

    [[nodiscard]] bool has_frames_until(std::uint64_t position) const noexcept;
    [[nodiscard]] bool ends_at(std::uint64_t position) const noexcept;
    [[nodiscard]] AudioFrame frame(std::uint64_t position) const noexcept;
    [[nodiscard]] std::uint64_t clip_frame(std::uint64_t position) const noexcept;
    void release_before(std::uint64_t position) noexcept;

private:
    void store(std::span<const float> samples) noexcept;
    void finish_or_loop() noexcept;

    std::shared_ptr<const AudioClip> clip_;
    bool loop_;
    std::uint64_t first_frame_;
    std::uint64_t next_frame_;
    OpusReader reader_;
    std::vector<AudioFrame> frames_;
    std::atomic<std::uint64_t> written_ = 0;
    std::atomic<std::uint64_t> needed_from_ = 0;
    std::atomic<bool> finished_ = false;
};

}
