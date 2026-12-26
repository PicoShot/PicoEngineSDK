#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

namespace pico
{

struct Wheel;

struct WheelShape
{
    Vec3 center{0.0f};
    float radius = 0.35f;
    float half_width = 0.1f;

    bool operator==(const WheelShape&) const = default;
};

[[nodiscard]] PICO_API WheelShape wheel_shape(const Wheel& wheel, const Mat4& transform, const Vec3& axle) noexcept;

}
