#pragma once

#include <pico/world/world.hpp>

namespace pico::detail
{

struct WorldAccess
{
    [[nodiscard]] static entt::registry& registry(World& world) noexcept { return world.registry_; }
    static void interpolate_fixed_steps(World& world) { world.interpolator_.resolve(world.registry_); }
};

}
