#pragma once

#include <pico/core/api.hpp>
#include <pico/math/coordinate_system.hpp>
#include <pico/math/types.hpp>

namespace pico
{

[[nodiscard]] PICO_API Quat look_rotation(const Vec3& direction, const Vec3& up = WORLD_UP) noexcept;
[[nodiscard]] PICO_API Quat rotate_towards(const Quat& current, const Quat& target, float max_radians) noexcept;
[[nodiscard]] PICO_API float angle_between(const Quat& first, const Quat& second) noexcept;

}
