#pragma once

#include <pico/core/api.hpp>
#include <pico/core/assert.hpp>
#include <pico/terrain/terrain_ground.hpp>
#include <pico/terrain/terrain_layout.hpp>
#include <pico/terrain/terrain_normal.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace pico
{

struct TerrainTileInfo
{
    std::uint16_t min_sample = 0;
    std::uint16_t max_sample = 0;
    bool has_holes = false;
    float error = 0.0f;

    bool operator==(const TerrainTileInfo&) const = default;
};

struct TerrainTileSurface
{
    std::vector<std::uint16_t> heights;
    std::vector<TerrainGround> ground;

    [[nodiscard]] bool empty() const noexcept { return heights.empty(); }

    bool operator==(const TerrainTileSurface&) const = default;
};

struct TerrainTile
{
    TerrainTileInfo info;
    std::vector<std::uint16_t> heights;
    std::vector<TerrainGround> ground;
    std::vector<TerrainNormal> normals;
    TerrainTileSurface under_paths;

    [[nodiscard]] static constexpr std::size_t height_index(std::int32_t x, std::int32_t z) noexcept
    {
        constexpr auto BORDER = static_cast<std::int32_t>(TERRAIN_HEIGHT_BORDER);
        return static_cast<std::size_t>(z + BORDER) * TERRAIN_HEIGHT_ROW + static_cast<std::size_t>(x + BORDER);
    }
    [[nodiscard]] static constexpr std::size_t sample_index(std::uint32_t x, std::uint32_t z) noexcept
    {
        return std::size_t{z} * TERRAIN_TILE_ROW + x;
    }

    [[nodiscard]] std::uint16_t height(std::int32_t x, std::int32_t z) const noexcept
    {
        return heights[height_index(x, z)];
    }
    [[nodiscard]] std::uint16_t height_under_paths(std::int32_t x, std::int32_t z) const noexcept
    {
        return under_paths.empty() ? height(x, z) : under_paths.heights[height_index(x, z)];
    }
    [[nodiscard]] TerrainGround ground_at(std::uint32_t x, std::uint32_t z) const noexcept
    {
        return ground[sample_index(x, z)];
    }

    bool operator==(const TerrainTile&) const = default;
};

using TerrainTileRef = std::shared_ptr<const TerrainTile>;

[[nodiscard]] PICO_API TerrainTileInfo measure_terrain_tile(const TerrainTile& tile);
[[nodiscard]] PICO_API TerrainTileRef terrain_tile_under_paths(const TerrainTileRef& tile);
[[nodiscard]] PICO_API TerrainTileRef terrain_tile_without_paths(const TerrainTileRef& tile);

}
