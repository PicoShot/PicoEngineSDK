#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/render_graph/render_graph_types.hpp>

#include <cstdint>

namespace pico::detail
{

struct HizPyramid
{
    RgTexture texture;
    Size size{};
    std::uint32_t mip_count = 0;
};

}
