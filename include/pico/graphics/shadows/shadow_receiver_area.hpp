#pragma once

#include <pico/core/geometry.hpp>

#include <cstdint>

namespace pico::detail
{

inline constexpr int SHADOW_RECEIVER_TEXELS = 16;

[[nodiscard]] constexpr Size shadow_receiver_size(Size shadow_map) noexcept
{
    return {shadow_map.width / SHADOW_RECEIVER_TEXELS, shadow_map.height / SHADOW_RECEIVER_TEXELS};
}

[[nodiscard]] constexpr std::uint32_t pack_shadow_receiver_area(const Rect& rect) noexcept
{
    const auto tiles = [](int texels) { return static_cast<std::uint32_t>(texels / SHADOW_RECEIVER_TEXELS); };
    return tiles(rect.x) | tiles(rect.y) << 11u | tiles(rect.size.width) << 22u;
}

}
