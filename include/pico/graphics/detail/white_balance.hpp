#pragma once

#include <pico/math/types.hpp>

namespace pico::detail
{

[[nodiscard]] Vec3 white_balance_in_cone_space(float temperature, float tint) noexcept;

}
