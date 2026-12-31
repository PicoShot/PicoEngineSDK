#pragma once

#include <pico/graphics/grass/detail/gpu_grass_data.hpp>

#include <array>
#include <cstdint>

namespace pico::detail
{

struct GpuMeadow
{
    std::array<std::uint32_t, GRASS_KINDS> root_colors{};
    std::array<std::uint32_t, GRASS_KINDS> top_colors{};
    std::array<float, GRASS_KINDS> covers{};
    std::array<float, GRASS_KINDS> shares{};
    std::array<float, GRASS_KINDS> patchiness{};
    float lean = 0.0f;
    float flexibility = 0.0f;
    float flowers = 0.0f;
    std::uint32_t flower_color = 0;

    bool operator==(const GpuMeadow&) const = default;
};

static_assert(sizeof(GpuMeadow) == 96);

}
