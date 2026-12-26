#pragma once

#include <pico/audio/detail/playback/playing_sounds.hpp>
#include <pico/audio/detail/playback/variation_picker.hpp>
#include <pico/audio/sound_handle.hpp>
#include <pico/audio/sound_library.hpp>

namespace pico::detail
{

struct SoundRequest
{
    SoundPlace place;
    float volume = 1.0f;
    float pitch = 1.0f;
    float fade_in_seconds = 0.0f;
    bool belongs_to_game = true;
};

class SoundPlayer
{
public:
    explicit SoundPlayer(PlayingSounds& sounds) noexcept : sounds_(sounds) {}

    void set_library(SoundLibrary* library) noexcept { library_ = library; }
    [[nodiscard]] SoundLibrary* library() const noexcept { return library_; }

    [[nodiscard]] SoundHandle play(AssetId sound, const SoundRequest& request);
    [[nodiscard]] SoundHandle play(const AssetKey& sound, const SoundRequest& request);
    void preload(AssetId sound) const;

private:
    PlayingSounds& sounds_;
    SoundLibrary* library_ = nullptr;
    VariationPicker variations_;
};

}
