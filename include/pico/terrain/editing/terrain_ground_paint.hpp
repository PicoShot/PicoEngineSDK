#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/terrain_ground.hpp>

#include <cstdint>

namespace pico
{

[[nodiscard]] PICO_API TerrainGround paint_ground(const TerrainGround& ground, std::uint32_t layer,
                                                  float amount) noexcept;
[[nodiscard]] PICO_API TerrainGround erase_ground_paint(const TerrainGround& ground, const TerrainGround& automatic,
                                                        float amount) noexcept;
[[nodiscard]] PICO_API TerrainGround renew_ground_under_paint(const TerrainGround& ground,
                                                              const TerrainGround& automatic) noexcept;
[[nodiscard]] PICO_API TerrainGround remove_ground_layer(const TerrainGround& ground, std::uint32_t layer,
                                                         std::uint32_t replacement) noexcept;

}
