#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_shape.hpp>

#include <cstdint>

namespace pico::detail
{

struct SunRay
{
    Vec3 to_sun{0.0f, 1.0f, 0.0f};
    float half_size = 0.0f;

    bool operator==(const SunRay&) const = default;
};

struct MountainShadowPlan
{
    UVec2 size{0};
    std::uint32_t cells_per_texel = 1;
    std::uint32_t step_count = 0;
    Vec2 texels_towards_sun{1.0f, 0.0f};
    Vec2 drop_per_step{0.0f};
};

[[nodiscard]] MountainShadowPlan plan_mountain_shadows(const TerrainShape& shape, const SunRay& sun) noexcept;

}
