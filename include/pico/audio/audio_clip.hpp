#pragma once

#include <pico/audio/audio_format.hpp>

#include <cstdint>
#include <memory>
#include <vector>

namespace pico
{

struct CompressedClip;

inline constexpr std::uint32_t AUDIO_PEAK_COUNT = 512;
inline constexpr float MAX_CLIP_VOLUME = 2.0f;

struct AudioPeak
{
    std::int16_t lowest = 0;
    std::int16_t highest = 0;
};

struct AudioLoop
{
    std::uint64_t begin = 0;
    std::uint64_t end = 0;

    bool operator==(const AudioLoop&) const = default;
};

struct AudioClip
{
    std::uint32_t channels = 1;
    std::uint64_t frame_count = 0;
    AudioLoop loop;
    float volume = 1.0f;
    std::vector<AudioPeak> peaks;
    std::vector<std::int16_t> samples;
    std::shared_ptr<const CompressedClip> compressed;

    [[nodiscard]] bool streamed() const noexcept { return compressed != nullptr; }
    [[nodiscard]] double seconds() const noexcept
    {
        return static_cast<double>(frame_count) / static_cast<double>(AUDIO_SAMPLE_RATE);
    }
};

}
