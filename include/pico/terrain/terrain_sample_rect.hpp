#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_shape.hpp>

#include <glm/common.hpp>

#include <cstdint>

namespace pico
{

struct TerrainSampleRect
{
    IVec2 first{0};
    IVec2 end{0};

    [[nodiscard]] static TerrainSampleRect of_terrain(const TerrainShape& shape, std::uint32_t level = 0) noexcept
    {
        return {.first = IVec2(0), .end = IVec2(shape.tiles_at(level) * TERRAIN_TILE_CELLS) + 1};
    }
    [[nodiscard]] static TerrainSampleRect of_tile(const TerrainTileId& tile) noexcept
    {
        const IVec2 corner = IVec2(tile.x, tile.z) * static_cast<std::int32_t>(TERRAIN_TILE_CELLS);
        return {.first = corner, .end = corner + static_cast<std::int32_t>(TERRAIN_TILE_ROW)};
    }
    [[nodiscard]] static TerrainSampleRect of_tile_with_border(const TerrainTileId& tile) noexcept
    {
        return of_tile(tile).grown(TERRAIN_HEIGHT_BORDER);
    }

    [[nodiscard]] IVec2 size() const noexcept { return end - first; }
    [[nodiscard]] IVec2 last() const noexcept { return end - 1; }
    [[nodiscard]] bool empty() const noexcept { return first.x >= end.x || first.y >= end.y; }
    [[nodiscard]] bool contains(const IVec2& sample) const noexcept
    {
        return sample.x >= first.x && sample.y >= first.y && sample.x < end.x && sample.y < end.y;
    }
    [[nodiscard]] TerrainSampleRect grown(std::int32_t samples) const noexcept
    {
        return {.first = first - samples, .end = end + samples};
    }
    [[nodiscard]] TerrainSampleRect overlap(const TerrainSampleRect& other) const noexcept
    {
        return {.first = glm::max(first, other.first), .end = glm::min(end, other.end)};
    }
    [[nodiscard]] TerrainSampleRect united(const TerrainSampleRect& other) const noexcept
    {
        if (empty() || other.empty())
        {
            return empty() ? other : *this;
        }
        return {.first = glm::min(first, other.first), .end = glm::max(end, other.end)};
    }
    [[nodiscard]] TerrainSampleRect affected_in_coarser_level() const noexcept
    {
        return {.first = {first.x >> 1, first.y >> 1}, .end = {(end.x >> 1) + 1, (end.y >> 1) + 1}};
    }
    [[nodiscard]] TerrainSampleRect needed_from_finer_level() const noexcept
    {
        return {.first = first * 2 - 1, .end = last() * 2 + 2};
    }

    bool operator==(const TerrainSampleRect&) const = default;
};

template <class Visit>
void each_terrain_part(const TerrainShape& shape, const Visit& visit, std::int32_t tiles_per_part = 8)
{
    const std::int32_t step = tiles_per_part * static_cast<std::int32_t>(TERRAIN_TILE_CELLS);
    const auto everything = TerrainSampleRect::of_terrain(shape);
    for (std::int32_t z = 0; z < everything.end.y; z += step)
    {
        for (std::int32_t x = 0; x < everything.end.x; x += step)
        {
            const IVec2 first(x, z);
            visit(everything.overlap({.first = first, .end = first + step}));
        }
    }
}

template <class Visit>
void each_tile_touching(const TerrainShape& shape, std::uint32_t level, const TerrainSampleRect& rect,
                        const Visit& visit)
{
    constexpr auto CELLS = static_cast<std::int32_t>(TERRAIN_TILE_CELLS);
    constexpr auto BORDER = static_cast<std::int32_t>(TERRAIN_HEIGHT_BORDER);
    const IVec2 last_tile = IVec2(shape.tiles_at(level)) - 1;
    const IVec2 first = glm::max((rect.first - BORDER - 1) / CELLS - 1, IVec2(0));
    const IVec2 last = glm::min((rect.last() + BORDER) / CELLS, last_tile);
    for (std::int32_t z = first.y; z <= last.y; ++z)
    {
        for (std::int32_t x = first.x; x <= last.x; ++x)
        {
            const TerrainTileId tile{level, static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(z)};
            if (!TerrainSampleRect::of_tile_with_border(tile).overlap(rect).empty())
            {
                visit(tile);
            }
        }
    }
}

}
