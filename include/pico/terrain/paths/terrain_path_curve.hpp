#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/paths/terrain_path.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace pico
{

struct TerrainPathNode
{
    Vec3 position{0.0f};
    float half_width = 0.0f;
    float place = 0.0f;
};

using TerrainPathSpan = std::array<TerrainPathPoint, 4>;

struct TerrainPathStretch
{
    TerrainPathSpan span;
    TerrainSampleRect area;
    std::vector<TerrainPathNode> nodes;
};

[[nodiscard]] float terrain_path_edge(const TerrainShape& shape, float half_width) noexcept;
[[nodiscard]] float terrain_path_reach(const TerrainShape& shape, const TerrainPathSettings& settings,
                                       float half_width) noexcept;
[[nodiscard]] PICO_API std::vector<TerrainPathStretch> trace_terrain_path(const TerrainShape& shape,
                                                                          const TerrainPath& path);
[[nodiscard]] std::vector<TerrainSampleRect> changed_path_areas(const TerrainShape& shape,
                                                                std::span<const TerrainPath> before,
                                                                std::span<const TerrainPath> after);

}
