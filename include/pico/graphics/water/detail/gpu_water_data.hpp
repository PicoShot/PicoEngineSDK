#pragma once

#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

struct GpuWater
{
    Vec3 origin{0.0f};
    std::uint32_t is_river = 0;
    Vec2 half_size{0.0f};
    Vec2 forward{0.0f, 1.0f};
    Vec3 color{0.0f};
    float extinction = 1.0f;
    float ripples = 0.0f;
    float ripples_per_metre = 1.0f;
    float wave_height = 0.0f;
    float waves_per_metre = 1.0f;
    float refraction = 0.0f;
    float caustics = 0.0f;
    float foam = 0.0f;
    float foam_width = 0.0f;
    float flow_speed = 0.0f;
    std::uint32_t cells_per_side = 0;
    Vec2 padding{0.0f};

    bool operator==(const GpuWater&) const = default;
};

struct GpuWaterNode
{
    Vec3 position{0.0f};
    float half_width = 0.0f;
    Vec2 across{1.0f, 0.0f};
    float metres = 0.0f;
    float slope = 0.0f;
};

static_assert(sizeof(GpuWater) == 96);
static_assert(sizeof(GpuWaterNode) == 32);

}
