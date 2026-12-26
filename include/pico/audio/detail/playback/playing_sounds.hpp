#pragma once

#include <pico/audio/audio.hpp>
#include <pico/audio/detail/playback/playing_sound.hpp>
#include <pico/audio/detail/playback/voice_pool.hpp>
#include <pico/audio/sound_handle.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace pico::detail
{

class BusControl;

class PlayingSounds
{
public:
    static constexpr std::size_t MAX_SOUNDS = 1024;

    PlayingSounds(VoicePool& voices, const BusControl& buses) noexcept : voices_(voices), buses_(buses) {}

    [[nodiscard]] SoundHandle play(PlayingSound sound);
    void stop(SoundHandle handle, float fade_seconds = 0.0f);
    void stop_all();
    void stop_game_sounds();

    [[nodiscard]] PlayingSound* find(SoundHandle handle);
    [[nodiscard]] const PlayingSound* find(SoundHandle handle) const;
    [[nodiscard]] double position_seconds(SoundHandle handle) const;

    void release_ended();
    void update(const AudioFrameTime& time, SoundLibrary* library);

    template <class Visit> void each(Visit&& visit)
    {
        for (std::uint32_t index = 0; index < slots_.size(); ++index)
        {
            if (slots_[index].sound)
            {
                visit(index, *slots_[index].sound);
            }
        }
    }

private:
    struct Slot
    {
        std::optional<PlayingSound> sound;
        std::uint32_t generation = 0;
    };

    [[nodiscard]] std::optional<std::uint32_t> free_slot();
    void stop_oldest_above_limit(const PlayingSound& next);
    [[nodiscard]] bool update_sound(PlayingSound& sound, const AudioFrameTime& time, SoundLibrary* library);
    [[nodiscard]] bool follow_clip(PlayingSound& sound, SoundLibrary* library);
    [[nodiscard]] bool advance(PlayingSound& sound, float delta_seconds) const;
    void release(Slot& slot);

    VoicePool& voices_;
    const BusControl& buses_;
    std::vector<Slot> slots_;
    std::uint64_t plays_ = 0;
};

}
