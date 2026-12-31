#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/paths/terrain_path.hpp>
#include <pico/terrain/terrain_region_file.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>
#include <pico/terrain/terrain_tile.hpp>

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace pico
{

class JobSystem;
class LoadedTerrain;
struct TerrainPlantChange;

enum class TerrainVersion : std::uint8_t
{
    BEFORE,
    AFTER,
};

struct TerrainTileEdit
{
    TerrainTileId id;
    TerrainTileBlock before;
    TerrainTileBlock after;
};

struct TerrainPlantListEdit
{
    UVec2 tile{0};
    TerrainPlantBlock before;
    TerrainPlantBlock after;
};

struct TerrainPathsEdit
{
    std::vector<TerrainPath> before;
    std::vector<TerrainPath> after;
};

struct TerrainEdit
{
    TerrainSampleRect changed;
    std::vector<TerrainTileEdit> tiles;
    std::vector<TerrainPlantListEdit> plants;
    std::optional<TerrainPathsEdit> paths;

    [[nodiscard]] bool empty() const noexcept { return tiles.empty() && plants.empty() && !paths; }
    [[nodiscard]] PICO_API std::size_t byte_count() const noexcept;
};

struct TerrainOriginals
{
    std::map<TerrainTileId, TerrainTileRef> tiles;
    std::map<TerrainTileId, TerrainPlantListRef> plants;
};

[[nodiscard]] PICO_API std::vector<TerrainPlantChange> original_plant_changes(const TerrainOriginals& before);
[[nodiscard]] PICO_API TerrainEdit record_terrain_edit(const LoadedTerrain& terrain, const TerrainOriginals& before,
                                                       const TerrainSampleRect& changed, JobSystem& jobs);
PICO_API bool show_terrain_version(LoadedTerrain& terrain, const TerrainEdit& edit, TerrainVersion version,
                                   JobSystem& jobs);

}
