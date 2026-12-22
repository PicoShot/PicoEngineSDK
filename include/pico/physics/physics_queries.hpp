#pragma once

#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct QueryFilter
{
    LayerMask layers;
    bool include_triggers = false;
    Entity ignored;
};

struct QueryHit
{
    Entity body;
    Entity collider;
    Vec3 point{0.0f};
    Vec3 normal{0.0f};
    float distance = 0.0f;
};

}
