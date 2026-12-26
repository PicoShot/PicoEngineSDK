#pragma once

#include <pico/assets/asset_key.hpp>
#include <pico/audio/audio_clip.hpp>
#include <pico/audio/audio_buses.hpp>
#include <pico/audio/audio_monitor.hpp>
#include <pico/audio/sound_handle.hpp>
#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/world/entity.hpp>

#include <map>
#include <memory>

namespace pico
{

class Physics;
class SoundLibrary;
class World;

struct AudioDesc
{
    bool open_device = true;
};

struct PlayOptions
{
    float volume = 1.0f;
    float pitch = 1.0f;
};

struct MusicOptions
{
    float volume = 1.0f;
    float fade_seconds = 1.0f;
};

struct StopOptions
{
    float fade_seconds = 0.0f;
};

struct ClipPlayOptions
{
    float volume = 1.0f;
    float pitch = 1.0f;
    bool loop = false;
    double start_seconds = 0.0;
};

struct AudioFrameTime
{
    float delta_seconds = 0.0f;
    bool game_paused = false;
    bool world_paused = false;
    bool minimized = false;
};

class PICO_API Audio
{
public:
    explicit Audio(World& world, const AudioDesc& desc = {});
    ~Audio();

    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    SoundHandle play(const AssetKey& sound, const PlayOptions& options = {});
    SoundHandle play_at(const AssetKey& sound, const Vec3& position, const PlayOptions& options = {});
    SoundHandle play_on(const Entity& entity, const AssetKey& sound, const PlayOptions& options = {});
    void preload(const AssetKey& sound);

    SoundHandle play_music(const AssetKey& music, const MusicOptions& options = {});
    void stop_music(const StopOptions& options = {.fade_seconds = 1.0f});
    [[nodiscard]] SoundHandle music() const noexcept;

    void stop(SoundHandle sound, const StopOptions& options = {});
    void set_volume(SoundHandle sound, float volume);
    void set_pitch(SoundHandle sound, float pitch);
    [[nodiscard]] bool is_playing(SoundHandle sound) const;
    [[nodiscard]] double position_seconds(SoundHandle sound) const;

    SoundHandle play(const Entity& source);
    void stop(const Entity& source, const StopOptions& options = {});
    [[nodiscard]] bool is_playing(const Entity& source) const;

    SoundHandle preview(const AssetKey& sound);
    SoundHandle preview_clip(std::shared_ptr<const AudioClip> clip, const ClipPlayOptions& options = {});

    void set_buses(const AudioBuses& buses);
    void set_player_volumes(const std::map<AudioBusId, float>& volumes);
    void set_output_muted(bool muted);
    void set_mute_when_minimized(bool muted);
    [[nodiscard]] AudioMonitor& monitor() noexcept;

    void set_blocking_layers(LayerMask layers);
    void set_physics(Physics* physics);

    void set_library(SoundLibrary* library);
    void start_game();
    void stop_game();
    void scene_changed();
    void update(const AudioFrameTime& time);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
