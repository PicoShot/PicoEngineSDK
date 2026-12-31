#pragma once

#include <pico/math/types.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

inline constexpr std::uint32_t EROSION_LEVELS = 5;
inline constexpr std::uint32_t EROSION_SIDE_STEP = 1u << (EROSION_LEVELS - 1);

struct ErosionLevel
{
    UVec2 size{0};
    std::uint32_t first_height = 0;
    float cell_size = 1.0f;
};

struct ErosionLevels
{
    std::vector<ErosionLevel> levels;
    std::vector<float> heights;
};

[[nodiscard]] ErosionLevels build_erosion_levels(const UVec2& size, float cell_size, std::span<const float> heights);

}
