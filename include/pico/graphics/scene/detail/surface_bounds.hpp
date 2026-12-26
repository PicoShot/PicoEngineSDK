#pragma once

#include <pico/graphics/material/material.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

[[nodiscard]] float surface_bounds_padding(const Material& material) noexcept;
[[nodiscard]] bool has_animated_surface(const Material& material) noexcept;
[[nodiscard]] std::uint32_t pack_surface_flags(const Material& material) noexcept;
[[nodiscard]] Vec3 padded_extent(const Vec3& extent, const Mat4& world, float padding) noexcept;

}
