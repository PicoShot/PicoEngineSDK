#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/audio/sound_handle.hpp>
#include <pico/world/components/audio/audio_source.hpp>
#include <pico/world/entity.hpp>

#include <cstdint>
#include <unordered_map>

namespace pico
{
class World;
}

namespace pico::detail
{

class PlayingSounds;
class SoundPlayer;

class SourceSounds
{
public:
    SourceSounds(World& world, SoundPlayer& player, PlayingSounds& sounds) noexcept
        : world_(world), player_(player), sounds_(sounds)
    {
    }

    void update();
    void clear() { sources_.clear(); }

    [[nodiscard]] SoundHandle play(const Entity& entity);
    void stop(const Entity& entity, float fade_seconds);
    [[nodiscard]] SoundHandle sound_of(const Entity& entity) const;

private:
    struct Source
    {
        SoundHandle sound;
        AssetId asset;
        std::uint64_t seen_in_update = 0;
    };

    void update_source(const Entity& entity, const AudioSource& component);
    void start(Source& source, const Entity& entity, const AudioSource& component);
    void forget_missing();

    World& world_;
    SoundPlayer& player_;
    PlayingSounds& sounds_;
    std::unordered_map<entt::entity, Source> sources_;
    std::uint64_t update_count_ = 0;
};

}
