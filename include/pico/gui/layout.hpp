#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/detail/containers.hpp>
#include <pico/gui/detail/metrics.hpp>
#include <pico/gui/detail/tables.hpp>
#include <pico/gui/drawing.hpp>
#include <initializer_list>
#include <optional>
#include <source_location>
#include <type_traits>

namespace pico::gui
{
struct Layout
{
    Length width{}, height{}, padding{}, gap{6};
    StringId id{};
};
namespace detail
{
struct Flow
{
    Flow* parent{};
    std::uint32_t window{};
    bool horizontal{}, first = true, child{}, visible = true, scoped{};
    float spacing{};
    float trailing_pad{};
};
struct AlignedGroupState
{
    Flow flow{};
    std::uint32_t storage_id{};
    bool scoped{};
};
PICO_API void begin_flow(Flow&, Layout, bool horizontal);
PICO_API void end_flow(Flow&);
PICO_API void begin_align_right(AlignedGroupState&, StringId id);
PICO_API void end_align_right(AlignedGroupState&);
PICO_API void begin_align_center(AlignedGroupState&, StringId id);
PICO_API void end_align_center(AlignedGroupState&);
PICO_API void next();
PICO_API void push_identity(std::uint64_t id);
struct ThemeScope
{
    PICO_API explicit ThemeScope(const Theme& next);
    PICO_API ~ThemeScope();
    ThemeScope(const ThemeScope&) = delete;
    ThemeScope& operator=(const ThemeScope&) = delete;
    const Theme* previous;
    int colors = 0;
    int variables = 0;
};
PICO_API const Theme& active_theme();
PICO_API void clip(int count, void* context, void (*draw)(void*, int));
PICO_API bool begin_grid(const char* name, std::initializer_list<Length> columns);
void flow(Layout options, bool horizontal, auto&& body)
{
    Flow state;
    begin_flow(state, options, horizontal);
    if (state.visible)
        body();
    end_flow(state);
}
}
struct WindowOptions
{
    bool* open = nullptr;
    Window flags{};
    bool borderless_content = false;
    glm::vec2 initial_size{};
    std::optional<glm::vec2> initial_position{};
};
inline void window(const char* title, WindowOptions options, auto&& body)
{
    if (options.initial_size.x > 0 || options.initial_size.y > 0)
        initial_window_size(options.initial_size);
    if (options.initial_position)
        initial_window_position(*options.initial_position);
    if (options.borderless_content)
        push_style_var(Style::WindowPadding, {0, 0});
    bool visible = begin_window(title, options.open, options.flags);
    if (options.borderless_content)
        pop_style_var();
    if (visible)
        body();
    end_window();
}
inline void window(const char* title, auto&& body)
{
    window(title, {}, body);
}
inline void dockspace(const char* name, auto&& body, DockOptions options = {})
{
    show_dock(name, options);
    body();
}
inline void scope(auto id, auto&& body)
{
    detail::push_identity(static_cast<std::uint64_t>(id));
    body();
    pop_id();
    pop_id();
}
inline void disabled(bool condition, auto&& body)
{
    begin_disabled(condition);
    body();
    end_disabled();
}
inline void themed(const Theme& theme, auto&& body)
{
    const detail::ThemeScope scope(theme);
    body();
}
namespace detail
{
struct SectionBody
{
    float progress{}, top{}, previous_max{}, height{};
    bool tree{};
};
PICO_API bool begin_section_body(SectionBody& state, const char* label, bool open, bool tree = false);
PICO_API void end_section_body(const SectionBody& state);
}
inline void section_body(const char* label, bool open, auto&& body)
{
    detail::SectionBody state;
    if (detail::begin_section_body(state, label, open))
    {
        body();
        detail::end_section_body(state);
    }
}
inline void section(const char* label, auto&& body, Tree flags = Tree::DefaultOpen)
{
    detail::next();
    section_body(label, collapsing_header(label, flags), body);
}
inline void row(Layout layout, auto&& body)
{
    detail::flow(layout, true, body);
}
inline void column(Layout layout, auto&& body)
{
    detail::flow(layout, false, body);
}
inline void row(auto&& body)
{
    row({}, body);
}
inline void column(auto&& body)
{
    column({}, body);
}
inline void align_right(StringId id, auto&& body)
{
    detail::AlignedGroupState state;
    detail::begin_align_right(state, id);
    body();
    detail::end_align_right(state);
}
inline void align_right(auto&& body, std::source_location location = std::source_location::current())
{
    std::uint64_t site = static_cast<std::uint64_t>(hash_id(location.file_name()));
    site ^= static_cast<std::uint64_t>(location.line()) * 0x9e3779b97f4a7c15ull;
    site ^= static_cast<std::uint64_t>(location.column()) * 0xbf58476d1ce4e5b9ull;
    align_right(StringId{site}, body);
}
inline void align_center(StringId id, auto&& body)
{
    detail::AlignedGroupState state;
    detail::begin_align_center(state, id);
    body();
    detail::end_align_center(state);
}
inline void align_center(auto&& body, std::source_location location = std::source_location::current())
{
    std::uint64_t site = static_cast<std::uint64_t>(hash_id(location.file_name()));
    site ^= static_cast<std::uint64_t>(location.line()) * 0x9e3779b97f4a7c15ull;
    site ^= static_cast<std::uint64_t>(location.column()) * 0xbf58476d1ce4e5b9ull;
    align_center(StringId{site}, body);
}
inline void main_menu(auto&& body)
{
    if (begin_main_menu_bar())
    {
        body();
        end_main_menu_bar();
    }
}
struct ToolbarOptions
{
    bool framed = true;
    bool stretch = false;
    Length padding{4};
    Length gap{4};
    StringId id{};
};
namespace detail
{
struct ToolbarState
{
    Flow flow{};
    glm::vec2 origin{};
    float available_width{};
    float pad{};
    bool framed{};
    bool stretch{};
    bool split{};
    bool scoped{};
};
PICO_API void begin_toolbar(ToolbarState& state, ToolbarOptions options);
PICO_API void end_toolbar(ToolbarState& state);
}
inline void toolbar(ToolbarOptions options, auto&& body)
{
    detail::ToolbarState state;
    detail::begin_toolbar(state, options);
    body();
    detail::end_toolbar(state);
}
inline void toolbar(auto&& body)
{
    toolbar({}, body);
}
PICO_API void toolbar_separator();
inline void grid(const char* name, std::initializer_list<Length> columns, auto&& body)
{
    detail::next();
    if (detail::begin_grid(name, columns))
    {
        body();
        end_table();
    }
}
inline void cell(auto&& body)
{
    if (table_next_column())
        column(body);
}
enum class SplitAxis
{
    X,
    Y
};
struct SplitOptions
{
    SplitAxis axis = SplitAxis::X;
    float ratio = .5f;
    Length height{}, min_first{64}, min_second{64};
};
namespace detail
{
PICO_API void split_panes(const char* name, SplitOptions options, void* context, void (*draw)(void*, bool));
}
inline void split(const char* name, SplitOptions options, auto&& first, auto&& second)
{
    auto pane = [&](bool leading)
    {
        if (leading)
            first();
        else
            second();
    };
    detail::split_panes(name, options, &pane,
                        [](void* context, bool leading) { (*static_cast<decltype(pane)*>(context))(leading); });
}
inline void split(const char* name, float ratio, auto&& left, auto&& right)
{
    split(name, SplitOptions{.ratio = ratio}, left, right);
}
template <class F> void virtual_list(int count, F&& draw)
{
    auto draw_row = [&](int index) { draw(index); };
    detail::clip(count, &draw_row,
                 [](void* context, int index) { (*static_cast<decltype(draw_row)*>(context))(index); });
}
inline void context_menu(auto&& body)
{
    if (detail::begin_context_menu())
    {
        body();
        detail::end_context_menu();
    }
}
inline void context_menu(const char* id, auto&& body)
{
    if (detail::begin_context_menu(id))
    {
        body();
        detail::end_context_menu();
    }
}
inline void window_context_menu(auto&& body)
{
    if (detail::begin_window_context_menu())
    {
        body();
        detail::end_context_menu();
    }
}
inline void popup(const char* name, auto&& body)
{
    if (begin_popup(name))
    {
        body();
        end_popup();
    }
}
inline void menu(const char* label, auto&& body)
{
    if (begin_menu(label))
    {
        body();
        end_menu();
    }
}
inline void tabs(const char* name, auto&& body)
{
    if (begin_tab_bar(name))
    {
        body();
        end_tab_bar();
    }
}
inline void tab(const char* label, TabOptions options, auto&& body)
{
    if (begin_tab_item(label, options))
    {
        body();
        end_tab_item();
    }
}
inline void tab(const char* label, auto&& body)
{
    tab(label, {}, body);
}
inline void tree(const char* label, Tree flags, auto&& body)
{
    detail::next();
    const bool open = tree_node(label, flags | Tree::NoTreePushOnOpen);
    detail::SectionBody state;
    if (detail::begin_section_body(state, label, open, true))
    {
        body();
        detail::end_section_body(state);
    }
}
inline void tree(const char* label, auto&& body)
{
    tree(label, Tree::SpanAvailWidth, body);
}
struct ModalOptions
{
    const char* icon{};
    bool dismissible{};
};
struct ConfirmationOptions
{
    const char* action = "Confirm";
    bool destructive{};
};
PICO_API bool confirm_dialog(const char* name, const char* message, ConfirmationOptions options = {});
PICO_API bool begin_modal(const char* name, ModalOptions options = {});
PICO_API void close_popup();
[[nodiscard]] PICO_API bool is_popup_open(const char* name);
inline void modal(const char* name, ModalOptions options, auto&& body)
{
    if (begin_modal(name, options))
    {
        body();
        end_popup();
    }
}
inline void modal(const char* name, auto&& body)
{
    modal(name, {}, body);
}
PICO_API void spacer(Length size = 8);
PICO_API float animate(StringId id, float target, float seconds = 0.15f);
}
