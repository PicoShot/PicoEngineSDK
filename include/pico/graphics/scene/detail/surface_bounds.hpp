#pragma once

#include <pico/graphics/material/material.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

struct SurfaceReach
{
    float metres = 0.0f;
    float sway = 0.0f;

    [[nodiscard]] bool moves() const noexcept { return metres > 0.0f || sway > 0.0f; }
    [[nodiscard]] float at(float distance_from_origin) const noexcept { return metres + sway * distance_from_origin; }
};

[[nodiscard]] SurfaceReach surface_reach(const Material& material) noexcept;
[[nodiscard]] bool has_animated_surface(const Material& material) noexcept;
[[nodiscard]] std::uint32_t pack_surface_flags(const Material& material) noexcept;
[[nodiscard]] float reach_from_origin(const Mat4& world, const Vec3& center, const Vec3& half_size) noexcept;
[[nodiscard]] Vec3 padded_extent(const Vec3& extent, const Mat4& world, float padding) noexcept;

}
