#pragma once

#include <pico/audio/detail/mixer/mix_messages.hpp>
#include <pico/audio/detail/playback/listener.hpp>
#include <pico/audio/detail/playback/playing_sound.hpp>

#include <optional>

namespace pico::detail
{

[[nodiscard]] float final_pitch(const PlayingSound& sound) noexcept;
[[nodiscard]] VoiceSettings mix_sound(const PlayingSound& sound, const std::optional<Listener>& listener) noexcept;

}
