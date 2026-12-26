#pragma once

#include <pico/audio/detail/playback/listener.hpp>

#include <optional>

namespace pico::detail
{

class PlayingSounds;

[[nodiscard]] float doppler_pitch(const Listener& listener, const Vec3& position, const Vec3& velocity,
                                  float strength) noexcept;
void update_doppler(PlayingSounds& sounds, const std::optional<Listener>& listener, float delta_seconds);

}
