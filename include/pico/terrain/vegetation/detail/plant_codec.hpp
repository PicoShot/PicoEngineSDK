#pragma once

#include <pico/terrain/vegetation/terrain_plant.hpp>

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace pico::detail
{

[[nodiscard]] std::vector<std::byte> compress_plants(std::span<const TerrainPlant> plants);
[[nodiscard]] std::optional<std::vector<TerrainPlant>> decompress_plants(std::span<const std::byte> compressed,
                                                                         std::size_t count);

}
