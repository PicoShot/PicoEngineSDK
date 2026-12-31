#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_layout.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace pico
{

struct TerrainShape
{
    static constexpr float HIGHEST_SAMPLE = std::numeric_limits<std::uint16_t>::max();

    UVec2 tiles{8, 8};
    float spacing = 1.0f;
    float min_height = -128.0f;
    float max_height = 384.0f;

    [[nodiscard]] UVec2 cells() const noexcept { return tiles * TERRAIN_TILE_CELLS; }
    [[nodiscard]] Vec2 size() const noexcept { return Vec2(cells()) * spacing; }
    [[nodiscard]] Vec2 corner() const noexcept { return size() * -0.5f; }
    [[nodiscard]] UVec2 regions() const noexcept
    {
        return (tiles + TERRAIN_REGION_TILES_PER_SIDE - 1u) / TERRAIN_REGION_TILES_PER_SIDE;
    }

    [[nodiscard]] float height_step() const noexcept { return (max_height - min_height) / HIGHEST_SAMPLE; }
    [[nodiscard]] float to_height(float sample) const noexcept { return min_height + sample * height_step(); }
    [[nodiscard]] float to_unrounded_sample(float height) const noexcept
    {
        return (height - min_height) / height_step();
    }
    [[nodiscard]] std::uint16_t to_sample(float height) const noexcept
    {
        return static_cast<std::uint16_t>(std::clamp(std::round(to_unrounded_sample(height)), 0.0f, HIGHEST_SAMPLE));
    }

    [[nodiscard]] UVec2 tiles_at(std::uint32_t level) const noexcept { return tiles >> level; }
    [[nodiscard]] bool contains(const TerrainTileId& tile) const noexcept
    {
        const auto count = tiles_at(tile.level);
        return tile.x < count.x && tile.z < count.y;
    }
    [[nodiscard]] bool overlaps(const TerrainTileId& tile) const noexcept
    {
        return (tile.x << tile.level) < tiles.x && (tile.z << tile.level) < tiles.y;
    }
    [[nodiscard]] bool has_parent(const TerrainTileId& tile) const noexcept
    {
        return tile.level + 1 < TERRAIN_LEVELS && contains(tile.parent());
    }
    [[nodiscard]] bool stays_loaded(const TerrainTileId& tile) const noexcept
    {
        return tile.level + 1 >= TERRAIN_REGION_LEVELS || !has_parent(tile);
    }

    bool operator==(const TerrainShape&) const = default;
};

}
