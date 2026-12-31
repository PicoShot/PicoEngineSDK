#pragma once

#include <pico/graphics/water/detail/gpu_water_data.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <optional>
#include <span>

namespace pico::detail
{

struct WaterCover
{
    std::uint32_t water = 0;
    float level = 0.0f;
};

[[nodiscard]] std::optional<float> lake_level_over(const GpuWater& lake, const Vec3& place) noexcept;
[[nodiscard]] std::optional<float> river_level_over(const GpuWater& river, std::span<const GpuWaterNode> nodes,
                                                    const Vec3& place) noexcept;

}
