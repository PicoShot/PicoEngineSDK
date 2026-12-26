#pragma once

#include <pico/audio/audio_clip.hpp>
#include <pico/audio/audio_monitor.hpp>
#include <pico/audio/detail/playback/motion.hpp>
#include <pico/audio/sound.hpp>
#include <pico/audio/sound_library.hpp>
#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <cstdint>
#include <memory>
#include <optional>

namespace pico::detail
{

struct SoundPlace
{
    enum class Kind : std::uint8_t
    {
        NOWHERE,
        POINT,
        ENTITY,
    };

    Kind kind = Kind::NOWHERE;
    Vec3 position{0.0f};
    Entity entity;

    [[nodiscard]] static SoundPlace at(const Vec3& position) { return {.kind = Kind::POINT, .position = position}; }
    [[nodiscard]] static SoundPlace on(const Entity& entity)
    {
        return {.kind = Kind::ENTITY, .position = entity.world_position(), .entity = entity};
    }
};

struct PlayingSound
{
    AssetId asset;
    AssetId clip_asset;
    std::optional<AudioClipHandle> clip_handle;
    std::shared_ptr<const AudioClip> clip;
    float clip_volume = 1.0f;
    SoundSettings settings;
    SoundPlace place;
    float volume = 1.0f;
    float pitch = 1.0f;
    float random_volume = 1.0f;
    float random_pitch = 1.0f;
    float fade = 1.0f;
    float fade_change_per_second = 0.0f;
    Motion motion;
    float doppler_pitch = 1.0f;
    float occlusion = 0.0f;
    std::uint64_t last_occlusion_check = 0;
    bool blocked = false;
    double frame = 0.0;
    std::optional<std::uint32_t> voice;
    std::uint64_t play_order = 0;
    SoundStatus status = SoundStatus::LOADING;
    float heard_volume = 0.0f;
    bool belongs_to_game = true;
    bool paused = false;
    bool just_started = true;

    [[nodiscard]] bool fading_out() const noexcept { return fade_change_per_second < 0.0f; }
    [[nodiscard]] bool in_world() const noexcept
    {
        return settings.space == SoundSpace::WORLD && place.kind != SoundPlace::Kind::NOWHERE;
    }
};

}
