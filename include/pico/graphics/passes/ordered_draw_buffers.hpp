#pragma once

#include <pico/graphics/render_graph/render_graph.hpp>

namespace pico
{
class RgPassContext;
struct RgDraw;
}

namespace pico::detail
{

class OrderedDrawList;
struct OrderedDrawRun;

struct OrderedDrawBuffers
{
    RgBuffer objects;
    RgBuffer commands;

    [[nodiscard]] static OrderedDrawBuffers create(RenderGraph& graph, const OrderedDrawList& draws);
    [[nodiscard]] bool valid() const noexcept { return commands.valid(); }
    void declare_upload(RgBuilder& builder) const;
    void upload(const OrderedDrawList& draws, RgPassContext& context) const;
    void set_run(const OrderedDrawList& draws, const OrderedDrawRun& run, RgDraw& draw) const;
};

}
