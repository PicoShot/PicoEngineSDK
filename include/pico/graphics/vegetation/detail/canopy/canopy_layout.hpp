#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_shape.hpp>

#include <cstdint>

namespace pico::detail
{

inline constexpr float DEEPEST_CROWN = 64.0f;
inline constexpr std::uint32_t CANOPY_MIPS = 4;

struct GpuCanopyTexel
{
    std::uint32_t top_and_depth = 0;
    std::uint32_t density = 0;
};

struct CanopyLayout
{
    UVec2 tiles{0};
    std::uint32_t texels_per_tile = 0;
    float tile_size = 0.0f;

    [[nodiscard]] UVec2 texels() const noexcept { return tiles * texels_per_tile; }
    [[nodiscard]] float texel_size() const noexcept { return tile_size / static_cast<float>(texels_per_tile); }
    [[nodiscard]] std::uint32_t texels_in_tile() const noexcept { return texels_per_tile * texels_per_tile; }
};

[[nodiscard]] CanopyLayout canopy_layout(const TerrainShape& shape) noexcept;

}
