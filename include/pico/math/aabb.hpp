#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct Aabb
{
    Vec3 min{0.0f};
    Vec3 max{0.0f};
};

}
