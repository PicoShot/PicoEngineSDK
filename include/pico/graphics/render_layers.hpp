#pragma once

#include <cstdint>

namespace pico
{

using RenderLayerMask = std::uint8_t;

inline constexpr std::uint32_t RENDER_LAYER_COUNT = 8;
inline constexpr RenderLayerMask DEFAULT_RENDER_LAYERS = 1u;
inline constexpr RenderLayerMask ALL_RENDER_LAYERS = 0xFFu;

[[nodiscard]] constexpr RenderLayerMask render_layer(std::uint32_t index) noexcept
{
    return index < RENDER_LAYER_COUNT ? static_cast<RenderLayerMask>(1u << index) : RenderLayerMask{0};
}

[[nodiscard]] constexpr bool shares_render_layer(RenderLayerMask first, RenderLayerMask second) noexcept
{
    return (first & second) != 0;
}

}
