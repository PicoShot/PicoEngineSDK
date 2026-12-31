#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/images/terrain_image.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <cstdint>

namespace pico
{

class JobSystem;
class TerrainStroke;

struct TerrainImageHeights
{
    float black = 0.0f;
    float white = 0.0f;
};

[[nodiscard]] PICO_API TerrainTiles build_terrain_from_image(const TerrainShape& shape, const TerrainImage& image,
                                                             JobSystem& jobs);

PICO_API bool import_terrain_heights(TerrainStroke& stroke, const TerrainImage& image,
                                     const TerrainImageHeights& heights);
PICO_API bool import_terrain_layer(TerrainStroke& stroke, const TerrainImage& image, std::uint32_t slot);
PICO_API bool import_terrain_holes(TerrainStroke& stroke, const TerrainImage& image);

}
