#pragma once

#include <pico/core/assert.hpp>
#include <pico/math/types.hpp>

#include <compare>
#include <cstddef>
#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t TERRAIN_TILE_CELLS = 128;
inline constexpr std::uint32_t TERRAIN_TILE_ROW = TERRAIN_TILE_CELLS + 1;
inline constexpr std::uint32_t TERRAIN_TILE_SAMPLES = TERRAIN_TILE_ROW * TERRAIN_TILE_ROW;
inline constexpr std::uint32_t TERRAIN_HEIGHT_BORDER = 1;
inline constexpr std::uint32_t TERRAIN_HEIGHT_ROW = TERRAIN_TILE_ROW + 2 * TERRAIN_HEIGHT_BORDER;
inline constexpr std::uint32_t TERRAIN_HEIGHT_SAMPLES = TERRAIN_HEIGHT_ROW * TERRAIN_HEIGHT_ROW;

inline constexpr std::uint32_t TERRAIN_LEVELS = 7;
inline constexpr std::uint32_t MAX_TERRAIN_TILES_PER_SIDE = 1u << (TERRAIN_LEVELS - 1);

inline constexpr std::uint32_t TERRAIN_REGION_LEVELS = 4;
inline constexpr std::uint32_t TERRAIN_REGION_TILES_PER_SIDE = 1u << (TERRAIN_REGION_LEVELS - 1);
inline constexpr std::uint32_t MAX_TERRAIN_REGIONS_PER_SIDE =
    MAX_TERRAIN_TILES_PER_SIDE / TERRAIN_REGION_TILES_PER_SIDE;

struct TerrainTileId
{
    std::uint32_t level = 0;
    std::uint32_t x = 0;
    std::uint32_t z = 0;

    [[nodiscard]] constexpr TerrainTileId parent() const noexcept { return {level + 1, x / 2, z / 2}; }
    [[nodiscard]] constexpr TerrainTileId child(std::uint32_t index) const noexcept
    {
        return {level - 1, x * 2 + (index & 1u), z * 2 + (index >> 1u)};
    }

    auto operator<=>(const TerrainTileId&) const = default;
};

inline constexpr std::uint32_t TERRAIN_CHILDREN = 4;
inline constexpr TerrainTileId TERRAIN_TOP_TILE{.level = TERRAIN_LEVELS - 1};

[[nodiscard]] constexpr std::uint32_t quadtree_tile_count(std::uint32_t levels) noexcept
{
    return ((1u << (2 * levels)) - 1) / 3;
}

[[nodiscard]] constexpr std::uint32_t quadtree_tile_index(const TerrainTileId& tile, std::uint32_t levels) noexcept
{
    const std::uint32_t tiles_per_side = 1u << (levels - 1 - tile.level);
    const std::uint32_t finer_tiles = quadtree_tile_count(levels) - quadtree_tile_count(levels - tile.level);
    return finer_tiles + tile.z * tiles_per_side + tile.x;
}

inline constexpr std::uint32_t MAX_TERRAIN_TILES = quadtree_tile_count(TERRAIN_LEVELS);
inline constexpr std::uint32_t TERRAIN_REGION_TILES = quadtree_tile_count(TERRAIN_REGION_LEVELS);

[[nodiscard]] constexpr std::uint32_t terrain_tile_index(const TerrainTileId& tile) noexcept
{
    return quadtree_tile_index(tile, TERRAIN_LEVELS);
}

[[nodiscard]] constexpr UVec2 terrain_region_of(const TerrainTileId& tile) noexcept
{
    const std::uint32_t shift = TERRAIN_REGION_LEVELS - 1 - tile.level;
    return {tile.x >> shift, tile.z >> shift};
}

[[nodiscard]] constexpr std::uint32_t terrain_region_slot(const TerrainTileId& tile) noexcept
{
    const std::uint32_t mask = (TERRAIN_REGION_TILES_PER_SIDE >> tile.level) - 1;
    return quadtree_tile_index({tile.level, tile.x & mask, tile.z & mask}, TERRAIN_REGION_LEVELS);
}

[[nodiscard]] constexpr TerrainTileId terrain_region_tile(const UVec2& region, std::uint32_t slot) noexcept
{
    std::uint32_t level = 0;
    std::uint32_t tiles_per_side = TERRAIN_REGION_TILES_PER_SIDE;
    while (slot >= tiles_per_side * tiles_per_side)
    {
        slot -= tiles_per_side * tiles_per_side;
        tiles_per_side /= 2;
        ++level;
    }
    return {level, region.x * tiles_per_side + slot % tiles_per_side,
            region.y * tiles_per_side + slot / tiles_per_side};
}

}
