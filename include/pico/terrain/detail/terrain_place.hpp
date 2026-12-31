#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <glm/common.hpp>

#include <cstdint>
#include <optional>

namespace pico::detail
{

struct TerrainPlace
{
    const TerrainTile* tile = nullptr;
    std::uint32_t level = 0;
    IVec2 cell{0};
    Vec2 inside{0.0f};
};

[[nodiscard]] std::optional<TerrainPlace> find_terrain_place(const TerrainTiles& tiles, const Vec2& position);
[[nodiscard]] float cell_sample(const TerrainTile& tile, const IVec2& cell, const Vec2& inside) noexcept;
[[nodiscard]] float cell_sample_under_paths(const TerrainTile& tile, const IVec2& cell, const Vec2& inside) noexcept;

}
