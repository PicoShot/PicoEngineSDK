#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct PlantPresser
{
    Vec3 center{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    Vec3 half_extents{0.0f};
    float radius = 0.0f;
};

}
