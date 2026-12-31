#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/vegetation/terrain_plant.hpp>

#include <cstddef>
#include <cstdint>
#include <span>

namespace pico
{

struct TerrainPlantCell
{
    std::size_t first = 0;
    std::size_t count = 0;
};

[[nodiscard]] PICO_API std::uint32_t terrain_plant_curve_place(const TerrainPlant& plant) noexcept;
[[nodiscard]] PICO_API TerrainPlantCell find_plant_cell(std::span<const TerrainPlant> sorted, std::uint32_t level,
                                                        std::uint32_t cell) noexcept;
[[nodiscard]] PICO_API UVec2 terrain_plant_cell_place(std::uint32_t cell) noexcept;
[[nodiscard]] PICO_API std::uint32_t terrain_plant_cell_at(const UVec2& place) noexcept;

}
