#pragma once

#include <pico/audio/detail/mixer/mix_messages.hpp>
#include <pico/audio/detail/playback/listener.hpp>
#include <pico/audio/detail/playback/playing_sound.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace pico::detail
{

class BusControl;
class PlayingSounds;
class VoicePool;

class VoiceSelection
{
public:
    static constexpr std::size_t MAX_AUDIBLE_SOUNDS = 64;

    void update(PlayingSounds& sounds, VoicePool& voices, BusControl& buses, const std::optional<Listener>& listener);

private:
    struct Candidate
    {
        PlayingSound* sound = nullptr;
        std::uint32_t owner = 0;
        VoiceSettings mix;
        float loudness = 0.0f;
    };

    void find_candidates(PlayingSounds& sounds, VoicePool& voices, BusControl& buses,
                         const std::optional<Listener>& listener);
    void drop_least_important(VoicePool& voices);

    std::vector<Candidate> candidates_;
};

}
