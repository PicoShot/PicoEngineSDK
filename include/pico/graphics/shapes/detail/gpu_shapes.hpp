#pragma once

#include <pico/graphics/shapes/shape_style.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace pico::detail
{

inline constexpr std::uint32_t SHAPE_CHANNEL_SHIFT = 2u;
inline constexpr std::uint32_t SHAPE_CHANNEL_BITS = 0xFFu;

struct GpuLine
{
    Vec3 start;
    std::uint32_t color;
    Vec3 end;
    std::uint32_t style;
};

struct GpuTriangle
{
    std::array<Vec3, 3> corners;
    std::uint32_t color;
    std::uint32_t style;
    std::uint32_t padding = 0;
};

struct GpuShapeInstance
{
    std::array<Vec4, 3> world_rows;
    float extrusion;
    std::uint32_t color;
    std::uint32_t style;
    std::uint32_t padding = 0;
};

struct GpuWireSegment
{
    Vec3 start;
    float start_extrusion;
    Vec3 end;
    float end_extrusion;
    std::uint32_t joined;
    std::array<std::uint32_t, 3> padding{};
};

struct GpuSolidVertex
{
    Vec3 position;
    float extrusion;
    Vec3 normal;
    float padding = 0.0f;
};

static_assert(sizeof(GpuLine) == 32);
static_assert(sizeof(GpuTriangle) == 48);
static_assert(sizeof(GpuShapeInstance) == 64);
static_assert(sizeof(GpuWireSegment) == 48);
static_assert(sizeof(GpuSolidVertex) == 32);

enum class WireShape : std::uint8_t
{
    BOX,
    SPHERE,
    CIRCLE,
    CAPSULE,
    CYLINDER,
    CONE,
    COUNT,
};

enum class SolidShape : std::uint8_t
{
    BOX,
    SPHERE,
    CAPSULE,
    CYLINDER,
    CONE,
    COUNT,
};

inline constexpr std::size_t WIRE_SHAPE_COUNT = static_cast<std::size_t>(WireShape::COUNT);
inline constexpr std::size_t SOLID_SHAPE_COUNT = static_cast<std::size_t>(SolidShape::COUNT);

[[nodiscard]] std::uint32_t pack_shape_color(const Vec4& srgb_color) noexcept;
[[nodiscard]] std::uint32_t pack_shape_style(const ShapeStyle& style, bool joined = false) noexcept;

[[nodiscard]] constexpr ShapeChannelMask channels_of(std::uint32_t packed_style) noexcept
{
    return static_cast<ShapeChannelMask>((packed_style >> SHAPE_CHANNEL_SHIFT) & SHAPE_CHANNEL_BITS);
}

}
