#pragma once

#include <pico/audio/audio_buses.hpp>
#include <pico/audio/audio_clip.hpp>
#include <pico/audio/detail/mixer/reverb_settings.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace pico::detail
{

inline constexpr std::size_t MAX_VOICES = 80;
inline constexpr std::uint32_t MASTER_BUS_INDEX = 0;
inline constexpr std::uint32_t PREVIEW_BUS_INDEX = MAX_AUDIO_BUSES;

class AudioStream;

struct VoiceSettings
{
    float left = 1.0f;
    float right = 1.0f;
    float pitch = 1.0f;
    float reverb = 0.0f;
    float openness = 1.0f;
    std::uint32_t bus = MASTER_BUS_INDEX;
    bool mix_to_mono = false;
};

struct BusSettings
{
    float volume = 1.0f;
    float volume_before_master = 1.0f;
    std::uint32_t parent = MASTER_BUS_INDEX;
};

struct BusMix
{
    std::array<BusSettings, MAX_AUDIO_BUSES> buses;
    std::array<std::uint32_t, MAX_AUDIO_BUSES> children_first{};
    std::uint32_t count = 1;
};

struct MixSnapshot
{
    std::array<VoiceSettings, MAX_VOICES> voices;
    BusMix buses;
    ReverbSettings reverb;
};

struct VoiceStart
{
    const AudioClip* clip = nullptr;
    AudioStream* stream = nullptr;
    std::uint64_t first_frame = 0;
    bool loop = false;
};

struct MixCommand
{
    enum class Type : std::uint8_t
    {
        START,
        STOP,
    };

    Type type = Type::STOP;
    std::uint32_t voice = 0;
    VoiceStart start;
};

}
