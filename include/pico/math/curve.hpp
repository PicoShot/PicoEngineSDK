#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <array>

namespace pico
{

[[nodiscard]] PICO_API Vec2 smooth_curve_point(const std::array<Vec2, 4>& points, float place) noexcept;

struct CurveValues
{
    std::array<float, 4> values{};
    std::array<float, 3> distances{};
};

[[nodiscard]] PICO_API float steady_curve_value(const CurveValues& curve, float place) noexcept;

}
