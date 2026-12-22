#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

namespace pico
{

[[nodiscard]] PICO_API Quat rotation_from_euler_degrees(const Vec3& degrees) noexcept;
[[nodiscard]] PICO_API Vec3 euler_degrees_from_rotation(const Quat& rotation,
                                                        const Vec3& nearest_to = Vec3{0.0f}) noexcept;
[[nodiscard]] PICO_API bool same_rotation(const Quat& first, const Quat& second) noexcept;

}
