#pragma once

#include <pico/math/types.hpp>

namespace pico::detail
{

[[nodiscard]] float box_volume_weight(const Mat4& box, const Vec3& point, float blend_distance);

}
