#pragma once

#include <pico/audio/audio_clip.hpp>
#include <pico/audio/compressed_audio.hpp>
#include <pico/core/result.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

struct OpusDecoder;

namespace pico::detail
{

class OpusReader
{
public:
    OpusReader(const CompressedClip& clip, std::uint32_t channels);

    void seek(std::uint64_t frame) noexcept;
    [[nodiscard]] Result<std::span<const float>> read();

private:
    struct DestroyDecoder
    {
        void operator()(OpusDecoder* decoder) const noexcept;
    };

    [[nodiscard]] Result<std::span<const float>> decode_next_packet();

    const CompressedClip& clip_;
    std::uint32_t channels_;
    std::unique_ptr<OpusDecoder, DestroyDecoder> decoder_;
    std::vector<float> samples_;
    std::size_t next_packet_ = 0;
    std::size_t frames_to_skip_ = 0;
};

}
