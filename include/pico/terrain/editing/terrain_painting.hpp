#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/editing/terrain_brush.hpp>
#include <pico/terrain/terrain_ground.hpp>

#include <cstdint>

namespace pico
{

class TerrainStroke;

struct TerrainPainting
{
    TerrainBrush brush;
    std::uint32_t layer_slot = 0;
    float opacity = 1.0f;
};

PICO_API bool paint_terrain(TerrainStroke& stroke, const TerrainPainting& painting, const TerrainDab& dab);
PICO_API bool unpaint_terrain(TerrainStroke& stroke, const TerrainBrush& brush, const TerrainDab& dab);
PICO_API bool set_terrain_holes(TerrainStroke& stroke, const Vec2& center, float radius, bool holes);
PICO_API bool remove_terrain_layer(TerrainStroke& stroke, std::uint32_t slot, std::uint32_t replacement);

}
