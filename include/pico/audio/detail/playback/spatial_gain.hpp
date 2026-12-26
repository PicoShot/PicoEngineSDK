#pragma once

#include <pico/audio/detail/playback/listener.hpp>
#include <pico/audio/sound.hpp>
#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

struct StereoGain
{
    float left = 0.0f;
    float right = 0.0f;
};

[[nodiscard]] PICO_API float distance_gain(const SoundSettings& sound, float distance) noexcept;
[[nodiscard]] PICO_API StereoGain spatial_gain(const SoundSettings& sound, const Listener& listener,
                                               const Vec3& position) noexcept;

}
