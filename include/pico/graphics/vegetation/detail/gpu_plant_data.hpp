#pragma once

#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/detail/gpu_transform.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

inline constexpr std::uint32_t PLANTS_PER_GROUP = 64;

inline constexpr std::uint32_t PLANT_CASTS_SHADOWS = 1u << 15u;
inline constexpr std::uint32_t PLANT_BECOMES_CARD = 1u << 31u;

struct GpuPlantGrowth
{
    GpuTransform part;
    Vec3 corner{0.0f};
    float place_step = 0.0f;
    float height_step = 0.0f;
    float nearest_distance = 0.0f;
    float farthest_distance = 0.0f;
    float farthest_spread = 0.0f;
    std::uint32_t first_plant = 0;
    std::uint32_t first_object = 0;
    std::uint32_t material = 0;
    std::uint32_t mesh = 0;
    std::uint32_t batch = NO_BATCH;
    std::uint32_t flags = 0;
    std::uint32_t traits = 0;
    float color_variation = 0.0f;
};

struct GpuPlantGroup
{
    std::uint32_t growth = 0;
    std::uint32_t first = 0;
    std::uint32_t count = 0;
    std::uint32_t padding = 0;
};

static_assert(sizeof(GpuPlantGrowth) == 112);
static_assert(sizeof(GpuPlantGroup) == 16);

}
