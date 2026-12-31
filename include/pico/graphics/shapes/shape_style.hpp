#pragma once

#include <pico/math/types.hpp>

#include <cstdint>

namespace pico
{

enum class ShapeOcclusion : std::uint8_t
{
    HIDDEN,
    DIMMED,
    ON_TOP,
};

enum class ShapeChannel : std::uint8_t
{
    DEBUG = 1u << 0u,
    GIZMOS = 1u << 1u,
    TOOLS = 1u << 2u,
};

using ShapeChannelMask = std::uint8_t;

inline constexpr ShapeChannelMask NO_SHAPE_CHANNELS = 0;

[[nodiscard]] constexpr ShapeChannelMask shape_channel_mask(ShapeChannel channel) noexcept
{
    return static_cast<ShapeChannelMask>(channel);
}

struct ShapeStyle
{
    Vec4 srgb_color{1.0f};
    float width_points = 1.5f;
    ShapeOcclusion occlusion = ShapeOcclusion::DIMMED;
    ShapeChannel channel = ShapeChannel::DEBUG;
    float seconds = 0.0f;
};

struct ShapeViewSettings
{
    ShapeChannelMask visible_channels = NO_SHAPE_CHANNELS;
    float pixels_per_point = 1.0f;
    float occluded_opacity = 0.25f;

    bool operator==(const ShapeViewSettings&) const = default;
};

}
