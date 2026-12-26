#pragma once

#include <pico/graphics/render_graph/render_graph_types.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

struct ScreenShadowSettings
{
    Vec3 to_light{0.0f, 1.0f, 0.0f};
    bool contact = false;
    bool soft = false;
};

struct ScreenShadows
{
    RgTexture contact;
    RgTexture soft_sun;
};

}
