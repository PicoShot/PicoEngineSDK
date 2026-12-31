#pragma once

#include <cstdint>

namespace pico::detail
{

inline constexpr float GRASS_CELL_SIZE = 4.0f;
inline constexpr float GRASS_TUFT_REACH = 2.5f;
inline constexpr std::uint32_t MOST_GRASS_GROUPS = 32768;
inline constexpr std::uint32_t GRASS_BLADE_SIZE = 16;
inline constexpr std::uint32_t GRASS_KINDS = 4;

struct GpuGrass
{
    float density = 0.0f;
    float clumping = 0.0f;
    float clumps_per_metre = 1.0f;
    float tussocks = 0.0f;
    float tussocks_per_metre = 1.0f;
    float visible_distance = 1.0f;
    float thinning_start = 1.0f;
    float lowest_normal = 0.0f;
    std::uint32_t is_mixed = 0;

    bool operator==(const GpuGrass&) const = default;
};

struct GpuGrassKind
{
    std::uint32_t root_color = 0;
    std::uint32_t tip_color = 0;
    std::uint32_t seed_color = 0;
    float color_variation = 0.0f;
    float height = 1.0f;
    float height_variation = 0.0f;
    float width = 0.0f;
    float lean = 0.0f;
    float flexibility = 0.0f;
    float seed_start = 1.0f;
    float seed_width = 0.0f;
    float share = 0.0f;
    float patchiness = 0.0f;
    float bunch = 1.0f;

    bool operator==(const GpuGrassKind&) const = default;
};

static_assert(sizeof(GpuGrass) == 36);
static_assert(sizeof(GpuGrassKind) == 56);

}
