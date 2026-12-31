#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/images/terrain_image.hpp>

#include <cstdint>
#include <optional>

namespace pico
{

class JobSystem;
class LoadedTerrain;

[[nodiscard]] PICO_API std::optional<TerrainImage> export_terrain_heights(LoadedTerrain& terrain, JobSystem& jobs);
[[nodiscard]] PICO_API std::optional<TerrainImage> export_terrain_layer(LoadedTerrain& terrain, std::uint32_t slot,
                                                                        JobSystem& jobs);
[[nodiscard]] PICO_API std::optional<TerrainImage> export_terrain_holes(LoadedTerrain& terrain, JobSystem& jobs);

}
