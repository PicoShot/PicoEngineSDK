#pragma once

#include <pico/graphics/render_graph/render_graph_types.hpp>

namespace pico::detail
{

struct ShadowReceivers
{
    RgTexture farthest;

    [[nodiscard]] bool valid() const noexcept { return farthest.valid(); }
};

}
