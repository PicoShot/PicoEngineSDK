#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/editing/terrain_brush.hpp>

#include <cstdint>

namespace pico
{

class TerrainStroke;

enum class SculptMode : std::uint8_t
{
    RAISE,
    LOWER,
    SET_HEIGHT,
    SMOOTH,
    NOISE,
    ERODE,
};

struct TerrainSculpting
{
    SculptMode mode = SculptMode::RAISE;
    TerrainBrush brush;
    float target_height = 0.0f;
    float noise_size = 20.0f;
    std::uint32_t noise_seed = 0;
    std::uint32_t rain_seed = 0;
};

PICO_API bool sculpt_terrain(TerrainStroke& stroke, const TerrainSculpting& sculpting, const TerrainDab& dab);

}
