#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/view_effects.hpp>
#include <pico/math/types.hpp>
#include <pico/world/world.hpp>

namespace pico
{

[[nodiscard]] PICO_API ViewEffects resolve_view_effects(World& world, Vec3 camera_position);

}
