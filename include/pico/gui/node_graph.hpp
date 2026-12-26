#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <algorithm>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace pico::gui
{
using NodeId = std::uint64_t;
using PinId = std::uint64_t;
using LinkId = std::uint64_t;

enum class PinDirection
{
    Input,
    Output
};

enum class PinShape
{
    Circle,
    Square,
    Diamond,
    Triangle
};

struct PinOptions
{
    glm::vec4 color{0.58f, 0.72f, 0.94f, 1.f};
    PinShape shape = PinShape::Circle;
    bool connected = false;
    std::uint32_t type_tag = 0;
};

struct NodeBodyOptions
{
    float min_zoom = 0.45f;
    bool takes_mouse = true;
};

struct NodeOptions
{
    glm::vec4 accent{0.26f, 0.52f, 0.88f, 1.f};
    std::string_view icon{};
    float width = 216.f;
    bool movable = true;
    bool selectable = true;
    bool deletable = true;
};

struct LinkOptions
{
    std::optional<glm::vec4> color{};
    float thickness = 2.4f;
    bool selectable = true;
};

struct NodeGraphOptions
{
    Length width = fill;
    Length height = fill;
    float grid_size = 24.f;
    bool snap_to_grid = false;
    float min_zoom = 0.25f;
    float max_zoom = 2.5f;
    bool show_grid = true;
    bool show_minimap = true;
    bool allow_self_links = false;
    bool read_only = false;
};

struct LinkRequest
{
    PinId output_pin = 0;
    PinId input_pin = 0;
};

struct NodeGraphEvents
{
    std::optional<LinkRequest> created_link{};
    std::optional<PinId> link_dropped_on_canvas{};
    std::vector<LinkId> deleted_links{};
    std::vector<NodeId> deleted_nodes{};
    std::optional<glm::vec2> context_menu_pos{};
    std::optional<NodeId> hovered_node{};
    bool selection_changed = false;
    bool nodes_moved = false;
    bool moving_nodes = false;
    bool hovered = false;
    glm::vec2 mouse_graph_pos{};
};

struct NodeGraphState
{
    glm::vec2 pan{};
    float zoom = 1.f;
    std::vector<NodeId> selected_nodes{};
    std::vector<LinkId> selected_links{};
    bool pending_frame_all = false;
    bool pending_frame_selection = false;

    [[nodiscard]] bool is_node_selected(NodeId id) const noexcept
    {
        return std::find(selected_nodes.begin(), selected_nodes.end(), id) != selected_nodes.end();
    }

    [[nodiscard]] bool is_link_selected(LinkId id) const noexcept
    {
        return std::find(selected_links.begin(), selected_links.end(), id) != selected_links.end();
    }

    void clear_selection() noexcept
    {
        selected_nodes.clear();
        selected_links.clear();
    }

    void select_node(NodeId id, bool additive = false)
    {
        if (!additive)
        {
            selected_nodes.clear();
            selected_links.clear();
        }
        if (!is_node_selected(id))
            selected_nodes.push_back(id);
    }

    void toggle_node_selection(NodeId id)
    {
        const auto it = std::find(selected_nodes.begin(), selected_nodes.end(), id);
        if (it != selected_nodes.end())
            selected_nodes.erase(it);
        else
            selected_nodes.push_back(id);
    }

    void select_link(LinkId id, bool additive = false)
    {
        if (!additive)
        {
            selected_nodes.clear();
            selected_links.clear();
        }
        if (!is_link_selected(id))
            selected_links.push_back(id);
    }

    void toggle_link_selection(LinkId id)
    {
        const auto it = std::find(selected_links.begin(), selected_links.end(), id);
        if (it != selected_links.end())
            selected_links.erase(it);
        else
            selected_links.push_back(id);
    }

    void frame_all() noexcept { pending_frame_all = true; }
    void frame_selection() noexcept { pending_frame_selection = true; }
};

namespace detail
{
struct NodeGraphContext;
PICO_API NodeGraphContext* begin_node_graph(const char* id, NodeGraphState& state, NodeGraphOptions options,
                                            NodeGraphEvents& events);
PICO_API void end_node_graph(NodeGraphContext* context, NodeGraphState& state, NodeGraphEvents& events);
PICO_API bool begin_graph_node(NodeGraphContext* context, NodeId id, std::string_view title, glm::vec2& position,
                               NodeOptions options);
PICO_API void end_graph_node(NodeGraphContext* context);
PICO_API void add_graph_pin(NodeGraphContext* context, PinId id, std::string_view label, PinDirection direction,
                            PinOptions options);
PICO_API bool begin_graph_node_body(NodeGraphContext* context, NodeBodyOptions options);
PICO_API void end_graph_node_body(NodeGraphContext* context);
PICO_API void add_graph_link(NodeGraphContext* context, LinkId id, PinId output_pin, PinId input_pin,
                             LinkOptions options);
}

class NodeScope
{
public:
    explicit NodeScope(detail::NodeGraphContext* context) noexcept : context_(context) {}

    void input_pin(PinId id, std::string_view label, PinOptions options = {}) const
    {
        detail::add_graph_pin(context_, id, label, PinDirection::Input, options);
    }

    void output_pin(PinId id, std::string_view label, PinOptions options = {}) const
    {
        detail::add_graph_pin(context_, id, label, PinDirection::Output, options);
    }

    void body(NodeBodyOptions options, auto&& draw_body) const
    {
        if (detail::begin_graph_node_body(context_, options))
        {
            draw_body();
            detail::end_graph_node_body(context_);
        }
    }

    void body(auto&& draw_body) const { body({}, draw_body); }

private:
    detail::NodeGraphContext* context_;
};

class NodeGraphScope
{
public:
    explicit NodeGraphScope(detail::NodeGraphContext* context) noexcept : context_(context) {}

    void node(NodeId id, std::string_view title, glm::vec2& position, NodeOptions options, auto&& draw_node) const
    {
        if (detail::begin_graph_node(context_, id, title, position, options))
        {
            draw_node(NodeScope(context_));
            detail::end_graph_node(context_);
        }
    }

    void node(NodeId id, std::string_view title, glm::vec2& position, auto&& draw_node) const
    {
        node(id, title, position, NodeOptions{}, draw_node);
    }

    void link(LinkId id, PinId output_pin, PinId input_pin, LinkOptions options = {}) const
    {
        detail::add_graph_link(context_, id, output_pin, input_pin, options);
    }

private:
    detail::NodeGraphContext* context_;
};

inline NodeGraphEvents node_graph(const char* id, NodeGraphState& state, NodeGraphOptions options, auto&& draw_graph)
{
    NodeGraphEvents events{};
    if (auto* context = detail::begin_node_graph(id, state, options, events))
    {
        draw_graph(NodeGraphScope(context));
        detail::end_node_graph(context, state, events);
    }
    return events;
}

inline NodeGraphEvents node_graph(const char* id, NodeGraphState& state, auto&& draw_graph)
{
    return node_graph(id, state, NodeGraphOptions{}, draw_graph);
}
}
