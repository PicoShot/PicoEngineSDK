#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace pico::gui
{
enum class FlameOrientation
{
    Icicle,
    Flame
};

enum class FlameColorMode
{
    WarmFlame,
    ByName,
    SelfHeat
};

enum class FlameSortMode
{
    HeaviestFirst,
    OriginalOrder,
    Alphabetical
};

struct FlameNode
{
    static constexpr std::size_t no_parent = static_cast<std::size_t>(-1);

    std::string_view name{};
    double total_ms = 0.0;
    std::size_t parent = no_parent;
    std::uint32_t calls = 1;
    std::optional<glm::vec4> color{};
    std::string_view detail{};
};

struct FlameGraphState
{
    std::optional<std::size_t> focused_node{};
    std::optional<std::size_t> selected_node{};
    float scroll_y = 0.f;

    void reset_focus() noexcept { focused_node.reset(); }
    void clear_selection() noexcept { selected_node.reset(); }
};

struct FlameGraphOptions
{
    Length width = fill;
    Length height = fill;
    FlameOrientation orientation = FlameOrientation::Icicle;
    FlameColorMode color_mode = FlameColorMode::WarmFlame;
    FlameSortMode sort_mode = FlameSortMode::HeaviestFirst;
    float row_height = 22.f;
    std::string_view filter{};
    std::string_view root_label{"All"};
    bool show_header = true;
};

struct FlameGraphEvents
{
    std::optional<std::size_t> hovered{};
    bool focus_changed = false;
    bool selection_changed = false;
    double matched_ms = 0.0;
    double matched_percent = 0.0;
    double root_total_ms = 0.0;
};

PICO_API FlameGraphEvents flame_graph(const char* id, std::span<const FlameNode> nodes, FlameGraphState& state,
                                      FlameGraphOptions options = {});
}
