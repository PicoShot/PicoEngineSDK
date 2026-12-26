#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/render_graph/render_graph_types.hpp>
#include <pico/math/types.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <string_view>

namespace pico::detail
{

inline constexpr std::uint32_t VIEW_DEPTH_MIPS = 5;
inline constexpr std::array<std::string_view, VIEW_DEPTH_MIPS> VIEW_DEPTH_OUTPUTS = {"out_z0", "out_z1", "out_z2",
                                                                                     "out_z3", "out_z4"};

inline constexpr std::uint32_t VIEW_DEPTH_TILE = 16;
inline constexpr std::array TRACED_PIXELS = {IVec2(0, 0), IVec2(1, 1), IVec2(1, 0), IVec2(0, 1)};

struct GroupCount
{
    std::uint32_t x = 1;
    std::uint32_t y = 1;
};

[[nodiscard]] constexpr GroupCount groups_covering(Size size, std::uint32_t group_size) noexcept
{
    return {(static_cast<std::uint32_t>(size.width) + group_size - 1) / group_size,
            (static_cast<std::uint32_t>(size.height) + group_size - 1) / group_size};
}

[[nodiscard]] constexpr Size half_size(Size size) noexcept
{
    return {std::max(1, (size.width + 1) / 2), std::max(1, (size.height + 1) / 2)};
}

[[nodiscard]] constexpr bool can_halve(Size size) noexcept
{
    return size.width >= 4 && size.height >= 4;
}

[[nodiscard]] constexpr std::uint32_t mip_chain_length(Size size, std::uint32_t limit) noexcept
{
    return std::min(limit, static_cast<std::uint32_t>(
                               std::bit_width(static_cast<std::uint32_t>(std::max(size.width, size.height)))));
}

[[nodiscard]] constexpr RgTextureDesc view_depth_desc(const char* name, Size size) noexcept
{
    return {.name = name,
            .size = size,
            .format = TextureFormat::R16_FLOAT,
            .mip_count = mip_chain_length(size, VIEW_DEPTH_MIPS)};
}

[[nodiscard]] inline IVec2 to_vector(Size size) noexcept
{
    return {size.width, size.height};
}

[[nodiscard]] inline Vec2 inverse(Size size) noexcept
{
    return {1.0f / static_cast<float>(size.width), 1.0f / static_cast<float>(size.height)};
}

}
