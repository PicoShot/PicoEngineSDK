#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

namespace pico::detail
{

struct Listener
{
    Vec3 position{0.0f};
    Vec3 right{1.0f, 0.0f, 0.0f};
    Vec3 velocity{0.0f};
    Entity entity;
};

}
