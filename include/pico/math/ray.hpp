#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct Ray
{
    Vec3 origin{0.0f};
    Vec3 direction{0.0f, 0.0f, 1.0f};

    [[nodiscard]] Vec3 at(float distance) const noexcept { return origin + direction * distance; }
};

}
