#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/audio/audio_buses.hpp>
#include <pico/reflection/describe.hpp>

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace pico
{

inline constexpr std::string_view SOUND_EXTENSION = ".psound";
inline constexpr std::size_t MAX_SOUND_VARIATIONS = 64;

enum class SoundSpace : std::uint8_t
{
    WORLD,
    EVERYWHERE,
};

enum class SoundFalloff : std::uint8_t
{
    NATURAL,
    LINEAR,
    NONE,
};

enum class SoundPriority : std::uint8_t
{
    LOW,
    NORMAL,
    HIGH,
};

struct SoundVariation
{
    AssetRef<AudioClip> clip;
    float weight = 1.0f;

    bool operator==(const SoundVariation&) const = default;
};

struct SoundSettings
{
    AudioBusId bus = EFFECTS_BUS;
    bool loop = false;
    float volume = 1.0f;
    float volume_variation = 0.0f;
    float pitch = 1.0f;
    float pitch_variation = 0.0f;
    SoundSpace space = SoundSpace::WORLD;
    SoundFalloff falloff = SoundFalloff::NATURAL;
    float min_distance = 1.0f;
    float max_distance = 50.0f;
    float doppler = 1.0f;
    float reverb = 1.0f;
    bool occlusion = true;
    SoundPriority priority = SoundPriority::NORMAL;
    std::int32_t max_playing = 8;

    bool operator==(const SoundSettings&) const = default;
};

struct Sound
{
    std::vector<SoundVariation> variations;
    SoundSettings settings;

    bool operator==(const Sound&) const = default;
};

constexpr auto describe(reflect::TypeTag<SoundSpace>)
{
    return reflect::enumeration<SoundSpace>("SoundSpace",
                                            {{SoundSpace::WORLD, "World"}, {SoundSpace::EVERYWHERE, "Everywhere"}});
}

constexpr auto describe(reflect::TypeTag<SoundFalloff>)
{
    return reflect::enumeration<SoundFalloff>(
        "SoundFalloff",
        {{SoundFalloff::NATURAL, "Natural"}, {SoundFalloff::LINEAR, "Linear"}, {SoundFalloff::NONE, "None"}});
}

constexpr auto describe(reflect::TypeTag<SoundPriority>)
{
    return reflect::enumeration<SoundPriority>(
        "SoundPriority",
        {{SoundPriority::LOW, "Low"}, {SoundPriority::NORMAL, "Normal"}, {SoundPriority::HIGH, "High"}});
}

constexpr auto describe(reflect::TypeTag<SoundVariation>)
{
    return reflect::type<SoundVariation>(
        "SoundVariation", {.display_name = "Variation"}, reflect::field<&SoundVariation::clip>("clip"),
        reflect::field<&SoundVariation::weight>("weight",
                                                {.display_range = {0.0f, 10.0f},
                                                 .display_format = "%.2f",
                                                 .tooltip = "How often this clip is picked compared to the others"}));
}

constexpr auto describe(reflect::TypeTag<SoundSettings>)
{
    using Settings = SoundSettings;
    constexpr auto IN_WORLD = reflect::when("space", SoundSpace::WORLD);
    return reflect::type<Settings>(
        "SoundSettings", {.display_name = "Settings"}, reflect::field<&Settings::bus>("bus"),
        reflect::field<&Settings::loop>("loop"),
        reflect::field<&Settings::volume>("volume", {.display_range = {0.0f, 2.0f}, .display_format = "%.2f"}),
        reflect::field<&Settings::volume_variation>("volume_variation",
                                                    {.display_range = {0.0f, 1.0f},
                                                     .display_format = "%.2f",
                                                     .tooltip = "How much quieter each play can randomly be"}),
        reflect::field<&Settings::pitch>("pitch", {.display_range = {0.1f, 4.0f}, .display_format = "%.2f"}),
        reflect::field<&Settings::pitch_variation>("pitch_variation",
                                                   {.display_range = {0.0f, 0.5f},
                                                    .display_format = "%.2f",
                                                    .tooltip = "How much higher or lower each play can randomly be"}),
        reflect::field<&Settings::space>(
            "space", {.tooltip = "World sounds come from a place. Everywhere sounds ignore distance and direction"}),
        reflect::field<&Settings::falloff>("falloff", {.shown_when = IN_WORLD}),
        reflect::field<&Settings::min_distance>("min_distance",
                                                {.display_step = 0.1f,
                                                 .display_format = "%.1f m",
                                                 .shown_when = IN_WORLD,
                                                 .tooltip = "The sound has its full volume up to this distance"}),
        reflect::field<&Settings::max_distance>("max_distance", {.display_step = 0.5f,
                                                                 .display_format = "%.1f m",
                                                                 .shown_when = IN_WORLD,
                                                                 .tooltip = "The sound is silent from this distance"}),
        reflect::field<&Settings::doppler>("doppler", {.display_range = {0.0f, 2.0f},
                                                       .display_format = "%.2f",
                                                       .shown_when = IN_WORLD,
                                                       .tooltip = "How much moving towards or away changes the pitch"}),
        reflect::field<&Settings::reverb>("reverb", {.display_range = {0.0f, 1.0f},
                                                     .display_format = "%.2f",
                                                     .shown_when = IN_WORLD,
                                                     .tooltip = "How much of the sound reaches reverb zones"}),
        reflect::field<&Settings::occlusion>(
            "occlusion", {.shown_when = IN_WORLD, .tooltip = "Colliders between the listener and the sound muffle it"}),
        reflect::field<&Settings::priority>("priority",
                                            {.tooltip = "Which sounds are kept when too many play at the same time"}),
        reflect::field<&Settings::max_playing>(
            "max_playing", {.display_range = {1.0f, 64.0f},
                            .tooltip = "Playing this sound again above this number stops the oldest one"}));
}

}
