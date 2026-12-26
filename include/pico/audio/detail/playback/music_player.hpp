#pragma once

#include <pico/assets/asset_key.hpp>
#include <pico/audio/sound_handle.hpp>

namespace pico::detail
{

class PlayingSounds;
class SoundPlayer;

class MusicPlayer
{
public:
    MusicPlayer(SoundPlayer& player, PlayingSounds& sounds) noexcept : player_(player), sounds_(sounds) {}

    SoundHandle play(const AssetKey& music, float volume, float fade_seconds);
    void stop(float fade_seconds);
    [[nodiscard]] SoundHandle playing() const noexcept { return playing_; }

private:
    SoundPlayer& player_;
    PlayingSounds& sounds_;
    SoundHandle playing_;
};

}
