#pragma once

#include <pico/terrain/paths/terrain_path_field.hpp>
#include <pico/terrain/rules/terrain_rules.hpp>
#include <pico/terrain/terrain_tile.hpp>

#include <span>
#include <vector>

namespace pico
{

class LoadedTerrain;

class TerrainPathShaper
{
public:
    explicit TerrainPathShaper(const LoadedTerrain& terrain);

    [[nodiscard]] std::span<const TracedTerrainPath> paths() const noexcept { return paths_; }
    [[nodiscard]] TerrainTileRef shape_tile(const TerrainTileId& id, const TerrainTileRef& ground) const;

private:
    TerrainShape shape_;
    TerrainRules rules_;
    std::vector<TracedTerrainPath> paths_;
};

}
