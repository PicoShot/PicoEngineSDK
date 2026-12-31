#pragma once

#include <pico/graphics/vegetation/plant_presser.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

struct GpuPlantPresser
{
    Vec3 center{0.0f};
    float radius = 0.0f;
    Vec4 inverse_rotation{0.0f, 0.0f, 0.0f, 1.0f};
    Vec3 half_extents{0.0f};
    float reach = 0.0f;
};

static_assert(sizeof(GpuPlantPresser) == 48);

[[nodiscard]] GpuPlantPresser gpu_presser(const PlantPresser& presser) noexcept;

}
