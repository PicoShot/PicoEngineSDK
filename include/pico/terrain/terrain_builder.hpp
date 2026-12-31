#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <cstdint>
#include <functional>

namespace pico
{

class JobSystem;

struct TerrainSample
{
    float height = 0.0f;
    TerrainGround ground;
};

using TerrainSampler = std::function<TerrainSample(const Vec2& position)>;

[[nodiscard]] PICO_API TerrainTile build_finest_tile(const TerrainShape& shape, const TerrainTileId& id,
                                                     const TerrainSampler& sampler);
[[nodiscard]] PICO_API TerrainTile build_coarse_tile(const TerrainTiles& tiles, const TerrainTileId& id);

PICO_API void build_coarse_levels(TerrainTiles& tiles, std::uint32_t first_level, JobSystem& jobs);
[[nodiscard]] PICO_API TerrainTiles build_terrain(const TerrainShape& shape, const TerrainSampler& sampler,
                                                  JobSystem& jobs);

}
