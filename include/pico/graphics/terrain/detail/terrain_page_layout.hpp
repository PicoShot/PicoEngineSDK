#pragma once

#include <pico/terrain/terrain_layout.hpp>

#include <cstdint>

namespace pico::detail
{

inline constexpr std::uint32_t TERRAIN_PAGE_SIZE = 132;
inline constexpr std::uint32_t TERRAIN_PAGE_COLUMNS = 32;
inline constexpr std::uint32_t TERRAIN_PAGE_ROWS = 16;
inline constexpr std::uint32_t TERRAIN_PAGES = TERRAIN_PAGE_COLUMNS * TERRAIN_PAGE_ROWS;

inline constexpr std::uint32_t TERRAIN_PATCH_CELLS = 16;
inline constexpr std::uint32_t TERRAIN_PATCHES_PER_SIDE = TERRAIN_TILE_CELLS / TERRAIN_PATCH_CELLS;
inline constexpr std::uint32_t TERRAIN_PATCHES_PER_TILE = TERRAIN_PATCHES_PER_SIDE * TERRAIN_PATCHES_PER_SIDE;
inline constexpr std::uint32_t MAX_TERRAIN_PATCHES = TERRAIN_PAGES * TERRAIN_PATCHES_PER_TILE;

static_assert(TERRAIN_PAGE_SIZE >= TERRAIN_HEIGHT_ROW);

}
