#pragma once

#include <pico/core/api.hpp>

#include <cstddef>
#include <cstdint>
#include <span>

namespace pico
{

class TerrainStroke;

inline constexpr std::size_t MOST_TERRAIN_PLANTS = 10'000'000;

PICO_API void remove_terrain_plant_kinds(TerrainStroke& stroke, std::span<const std::uint32_t> kinds);
PICO_API bool scatter_terrain_plants(TerrainStroke& stroke, std::span<const std::uint32_t> kinds);

}
