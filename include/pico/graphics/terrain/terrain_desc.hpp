#pragma once

#include <pico/graphics/outline.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/loaded_terrain.hpp>

#include <cstdint>

namespace pico
{

struct TerrainDesc
{
    TerrainRef terrain;
    Vec3 position{0.0f};
    std::uint32_t pick_id = 0;
    RenderLayer layer;
    bool cast_shadows = true;
    OutlineStyle outline = OutlineStyle::NONE;
};

}
