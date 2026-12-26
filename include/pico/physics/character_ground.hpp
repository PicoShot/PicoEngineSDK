#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct CharacterGround
{
    Entity body;
    Entity collider;
    Vec3 point{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
    Vec3 velocity{0.0f};
};

}
