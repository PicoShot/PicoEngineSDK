#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_detail.hpp>
#include <pico/terrain/terrain_shape.hpp>

#include <span>

namespace pico::detail
{

struct PlantArea
{
    Vec3 low{0.0f};
    Vec3 high{0.0f};

    [[nodiscard]] float distance_to(std::span<const TerrainViewer> viewers) const noexcept;
    [[nodiscard]] bool is_between(std::span<const TerrainViewer> viewers, float nearest, float farthest) const noexcept;
    [[nodiscard]] PlantArea grown(float distance) const noexcept { return {low - distance, high + distance}; }
};

struct PlantTileRect
{
    UVec2 first{0};
    UVec2 end{0};
};

[[nodiscard]] PlantTileRect plant_tiles_around(const TerrainShape& shape, const Vec3& viewer, float distance) noexcept;

}
