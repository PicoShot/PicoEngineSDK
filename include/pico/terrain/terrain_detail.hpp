#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <span>
#include <vector>

namespace pico
{

struct TerrainViewer
{
    Vec3 position{0.0f};
    float pixels_per_metre = 1.0f;
    bool is_orthographic = false;
};

struct TerrainDetail
{
    float shape_error_pixels = 1.5f;
    float ground_sample_pixels = 8.0f;
};

struct WantedTiles
{
    TerrainTileId parent;
    float importance = 0.0f;
};

[[nodiscard]] std::vector<WantedTiles> find_wanted_tiles(const TerrainTiles& tiles,
                                                         std::span<const TerrainViewer> viewers,
                                                         const TerrainDetail& detail);

}
