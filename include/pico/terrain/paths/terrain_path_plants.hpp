#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/paths/terrain_path_field.hpp>
#include <pico/terrain/terrain_shape.hpp>
#include <pico/terrain/vegetation/terrain_plant_list.hpp>

#include <span>
#include <vector>

namespace pico
{

[[nodiscard]] TerrainPlantListRef keep_plants_off_paths(const TerrainShape& shape,
                                                        std::span<const TracedTerrainPath> paths, const UVec2& tile,
                                                        std::vector<TerrainPlant> plants);

}
