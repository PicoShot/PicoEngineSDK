#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/editing/terrain_brush.hpp>
#include <pico/terrain/vegetation/terrain_plant_find.hpp>
#include <pico/terrain/vegetation/terrain_plant_seeder.hpp>

#include <cstdint>
#include <optional>

namespace pico
{

class TerrainStroke;

struct TerrainPlanting
{
    TerrainBrush brush;
    std::uint32_t kind = 0;
    TerrainPlantPlaces places = TerrainPlantPlaces::MATCHING;
    std::uint32_t seed = 0;
    std::uint32_t least_tries = 0;
};

struct TerrainPlantThinning
{
    TerrainBrush brush;
    std::optional<std::uint32_t> kind;
    std::uint32_t seed = 0;
};

PICO_API bool plant_terrain(TerrainStroke& stroke, const TerrainPlanting& planting, const TerrainDab& dab);
PICO_API void thin_terrain_plants(TerrainStroke& stroke, const TerrainPlantThinning& thinning, const TerrainDab& dab);
PICO_API void remove_terrain_plants(TerrainStroke& stroke, const TerrainPlantSearch& search);

}
