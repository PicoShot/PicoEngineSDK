#pragma once

#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/sky/sky_lights.hpp>

namespace pico::detail
{

[[nodiscard]] Vec3 light_reaching_clouds(const Sky& sky, const SkyLight& light, float cloud_altitude) noexcept;

}
