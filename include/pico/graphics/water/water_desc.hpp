#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>
#include <pico/water/water_look.hpp>

namespace pico
{

struct WaterDesc
{
    Vec3 position{0.0f};
    Vec2 forward{0.0f, 1.0f};
    Vec2 size{1.0f};
    WaterLook look;
    RenderLayer layer;
};

}
