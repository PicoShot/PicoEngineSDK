#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/terrain/terrain_region_file.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class FileSystem;
class JobSystem;
class LoadedTerrain;

[[nodiscard]] PICO_API std::vector<UVec2> terrain_region_places(const TerrainShape& shape);
[[nodiscard]] PICO_API std::string terrain_region_folder(std::string_view terrain_path);
[[nodiscard]] PICO_API std::string terrain_region_path(std::string_view terrain_path, const UVec2& place);
[[nodiscard]] PICO_API Result<> write_new_terrain_regions(FileSystem& files, std::string_view terrain_path,
                                                          const TerrainTiles& tiles, JobSystem& jobs);
[[nodiscard]] PICO_API Result<> write_flat_terrain_regions(FileSystem& files, std::string_view terrain_path,
                                                           const TerrainShape& shape, float height, JobSystem& jobs);
[[nodiscard]] PICO_API Result<TerrainRegionRecords> write_changed_terrain_region(
    FileSystem& files, std::string_view region_path, const UVec2& place, const LoadedTerrain& terrain, JobSystem& jobs);

}
