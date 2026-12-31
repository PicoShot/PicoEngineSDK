#pragma once

#include <pico/graphics/grass/detail/gpu_grass_data.hpp>
#include <pico/graphics/grass/detail/meadow/gpu_meadow_data.hpp>
#include <pico/graphics/quality/landscape_quality.hpp>
#include <pico/terrain/vegetation/terrain_grass.hpp>

#include <array>

namespace pico::detail
{

struct DescribedGrass
{
    GpuGrass grass;
    std::array<GpuGrassKind, GRASS_KINDS> kinds{};
    GpuMeadow meadow;
};

[[nodiscard]] DescribedGrass describe_grass(const TerrainGrass& grass, const GrassScale& scale) noexcept;

}
