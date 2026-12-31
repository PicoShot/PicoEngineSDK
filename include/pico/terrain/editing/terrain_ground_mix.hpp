#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/terrain_ground.hpp>

namespace pico
{

[[nodiscard]] PICO_API TerrainGround mix_terrain_ground(const TerrainGround& from, const TerrainGround& to,
                                                        float amount) noexcept;

}
