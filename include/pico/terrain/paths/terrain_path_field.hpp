#pragma once

#include <pico/terrain/editing/terrain_grid.hpp>
#include <pico/terrain/paths/terrain_path_curve.hpp>

#include <limits>
#include <optional>
#include <span>

namespace pico
{

struct NearestTerrainPath
{
    float distance_squared = std::numeric_limits<float>::infinity();
    float height = 0.0f;
    float half_width = 0.0f;
};

using TerrainPathField = TerrainGrid<NearestTerrainPath>;

struct TracedTerrainPath
{
    TerrainPathSettings settings;
    std::vector<TerrainPathStretch> stretches;
};

[[nodiscard]] std::optional<TerrainPathField> measure_path_distances(const TerrainShape& shape,
                                                                     const TracedTerrainPath& path,
                                                                     const TerrainSampleRect& area);

}
