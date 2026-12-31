#pragma once

#include <pico/graphics/render_graph/render_graph_types.hpp>

namespace pico::detail
{

struct CullOutputs
{
    RgBuffer commands;
    RgBuffer draw_counts;
    RgBuffer instances;
};

struct CulledDraws
{
    CullOutputs depth;
    CullOutputs shading;
};

}
