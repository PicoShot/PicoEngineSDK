#pragma once

#include <pico/graphics/grass/detail/meadow/gpu_meadow_data.hpp>
#include <pico/terrain/vegetation/terrain_grass.hpp>

namespace pico::detail
{

[[nodiscard]] GpuMeadow describe_meadow(const TerrainGrass& grass) noexcept;

}
