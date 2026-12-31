#pragma once

#include <pico/graphics/terrain/detail/gpu_terrain_data.hpp>
#include <pico/graphics/terrain/detail/terrain_page_layout.hpp>
#include <pico/terrain/terrain_tile.hpp>

#include <array>
#include <cstdint>

namespace pico::detail
{

using TerrainPatches = std::array<GpuTerrainPatch, TERRAIN_PATCHES_PER_TILE>;

[[nodiscard]] constexpr std::uint32_t pack_sample_range(std::uint16_t lowest, std::uint16_t highest) noexcept
{
    return std::uint32_t{lowest} | std::uint32_t{highest} << 16u;
}

[[nodiscard]] constexpr UVec2 unpack_sample_range(std::uint32_t range) noexcept
{
    return {range & 0xFFFFu, range >> 16u};
}

[[nodiscard]] TerrainPatches measure_patches(const TerrainTile& tile);

}
