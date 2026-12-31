#pragma once

#include <pico/terrain/editing/terrain_grid.hpp>

#include <cstdint>

namespace pico
{

struct TerrainRain
{
    Vec2 center{0.0f};
    float radius = 0.0f;
    float cell_size = 1.0f;
    std::uint32_t drops = 0;
    std::uint32_t seed = 0;
};

void rain_on_terrain(TerrainGrid<float>& heights, const TerrainRain& rain);

}
