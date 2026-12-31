#pragma once

#include <pico/graphics/water/detail/gpu_water_data.hpp>
#include <pico/math/aabb.hpp>
#include <pico/terrain/paths/terrain_path.hpp>
#include <pico/terrain/terrain_shape.hpp>

#include <cstdint>
#include <vector>

namespace pico::detail
{

struct RiverStretch
{
    std::uint32_t first_node = 0;
    std::uint32_t node_count = 0;
    Aabb bounds;
};

struct RiverSurface
{
    std::vector<GpuWaterNode> nodes;
    std::vector<RiverStretch> stretches;
};

[[nodiscard]] RiverSurface trace_river_surface(const TerrainShape& shape, const TerrainPath& path);

}
