#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/chart.hpp>
#include <pico/gui/console_view.hpp>
#include <pico/gui/curve.hpp>
#include <pico/gui/flame_graph.hpp>
#include <pico/gui/gradient.hpp>
#include <pico/gui/histogram.hpp>
#include <pico/gui/node_graph.hpp>
#include <pico/gui/profiler_timeline.hpp>
#include <pico/gui/range_bar.hpp>
#include <pico/gui/timeline.hpp>
#include <pico/gui/viewport.hpp>
#include <pico/gui/viewport_overlay.hpp>
#include <pico/gui/viewport_toolbar.hpp>
#include <pico/gui/mixed_fields.hpp>
#include <pico/gui/list_editor.hpp>
#include <pico/gui/tree_view.hpp>
#include <pico/gui/thumbnail_grid.hpp>
#include <pico/gui/object_reference.hpp>
#include <pico/gui/asset_picker.hpp>
#include <pico/gui/search_menu.hpp>
#include <pico/gui/command_palette.hpp>
#include <pico/gui/image_ref.hpp>
#include <pico/gui/layout.hpp>
#include <pico/gui/transfer.hpp>
#include <pico/gui/detail/fields.hpp>
#include <glm/ext/quaternion_float.hpp>
#include <cstdint>
#include <span>
#include <string>
#include <vector>
#include <type_traits>
namespace pico::gui
{
PICO_API std::optional<std::size_t> breadcrumbs(const char* id, std::span<const std::string_view> path);

enum class NotificationTone
{
    Info,
    Success,
    Warning,
    Error
};
struct NotificationOptions
{
    NotificationTone tone = NotificationTone::Info;
    std::string_view description{};
    float seconds = 4;
};
PICO_API void notify(std::string_view title, NotificationOptions options = {});

struct StatusItem
{
    std::string_view label;
    const char* icon = nullptr;
    const char* tooltip = nullptr;
    bool interactive = false;
    bool selected = false;
};
PICO_API std::optional<std::size_t> status_bar(std::span<const StatusItem> items);

enum class ButtonSize
{
    Small,
    Medium,
    Large
};
struct ButtonOptions
{
    const char* icon = nullptr;
    Variant variant{};
    ButtonSize size = ButtonSize::Medium;
    Length width{}, height{};
    bool disabled = false;
    StringId id{};
    bool selected = false;
    bool loading = false;
};
struct InputOptions
{
    const char* placeholder = "";
    Length width{};
    bool clearable = false;
    bool search = false;
    bool request_focus = false;
};
struct MultilineOptions
{
    const char* placeholder = "";
    Length width{};
    int rows = 4;
    bool wrap = true;
    bool read_only = false;
    bool allow_tabs = false;
};
enum class RenameResult
{
    Editing,
    Submitted,
    Cancelled
};
enum class RenameSelection
{
    All,
    FileStem
};
[[nodiscard]] PICO_API RenameResult inline_rename(const char* id, std::string& draft, bool request_focus,
                                                  RenameSelection selection = RenameSelection::All);

struct TextOptions
{
    TextStyle style{};
};
template <typename T> struct Range
{
    T min{}, max{1};
    const char* format = std::is_integral_v<T> ? "%d" : "%.3f";
    bool clamp = false;
};
struct DragOptions
{
    float speed = 0.05f, min = 0, max = 0;
    const char* format = "%.3f";
    std::optional<float> reset{};
    bool* linked = nullptr;
};
PICO_API Interaction button(const char* label, ButtonOptions options = {});
namespace detail
{
PICO_API bool begin_split_button(const char* label, ButtonOptions options, Interaction& primary);
PICO_API void end_split_button();
}
inline Interaction split_button(const char* label, ButtonOptions options, auto&& menu)
{
    Interaction primary{};
    if (detail::begin_split_button(label, options, primary))
    {
        menu();
        detail::end_split_button();
    }
    return primary;
}
inline Interaction split_button(const char* label, auto&& menu)
{
    return split_button(label, {}, menu);
}
PICO_API std::optional<std::size_t> choices(const char* key, std::span<const char* const> labels, std::size_t selected);
PICO_API Interaction toggle(const char* label, bool& value);
PICO_API Interaction checkbox(const char* label, bool& value);

struct ComponentCardOptions
{
    const char* icon = nullptr;
    bool* enabled = nullptr;
    bool default_open = true;
    bool changed = false;
};

namespace detail
{
PICO_API bool component_header(const char* label, ComponentCardOptions options, bool has_menu);
}

inline void component_card(const char* label, ComponentCardOptions options, auto&& body, auto&& menu)
{
    constexpr bool has_menu = !std::is_same_v<std::remove_cvref_t<decltype(menu)>, std::nullptr_t>;
    detail::next();
    push_id(label, nullptr);
    const bool open = detail::component_header(label, options, has_menu);
    if constexpr (has_menu)
        popup("##component_menu", menu);
    section_body("##component_body", open, body);
    pop_id();
}

inline void component_card(const char* label, ComponentCardOptions options, auto&& body)
{
    component_card(label, options, body, nullptr);
}
namespace detail
{
PICO_API void begin_changed_field();
PICO_API bool end_changed_field(const char* id);
}
inline void changed_field(const char* id, auto&& field, auto&& menu)
{
    detail::begin_changed_field();
    field();
    if (detail::end_changed_field(id))
    {
        menu();
        end_popup();
    }
}

struct ListItemOptions
{
    const char* icon = nullptr;
    std::string_view description{};
    std::string_view meta{};
    bool selected = false;
    bool disabled = false;
    std::optional<glm::vec4> icon_color;
    ImageRef texture{};
    RenameSelection rename_selection = RenameSelection::All;
};
PICO_API Interaction list_item(const char* key, std::string_view title, ListItemOptions options = {});
PICO_API RenameResult list_item_rename(const char* key, std::string& draft, bool request_focus,
                                       ListItemOptions options = {});
enum class BadgeTone
{
    Neutral,
    Accent,
    Success,
    Warning,
    Error,
    Busy
};
enum class BadgeVariant
{
    Soft,
    Primary,
    Secondary,
    Tertiary
};
PICO_API void badge(std::string_view label, BadgeTone tone = BadgeTone::Accent,
                    BadgeVariant variant = BadgeVariant::Soft);
PICO_API void color_swatch(glm::vec4 color);
PICO_API bool copy_button(const char* label, const char* content, ButtonSize size = ButtonSize::Medium);
PICO_API void copy_to_clipboard(const char* content);
PICO_API Interaction selectable(const char* label, bool selected = false);
PICO_API Interaction multiline_input(const char* label, std::string& value, MultilineOptions options = {});
PICO_API Interaction input(const char* label, std::string& value, InputOptions options = {});
PICO_API Interaction slider(const char* label, float& value, Range<float> options = {});
PICO_API Interaction slider(const char* label, int& value, Range<int> options = {});
struct TrackSliderOptions
{
    Length width{100};
    const char* smaller_icon = nullptr;
    const char* larger_icon = nullptr;
};
PICO_API Interaction track_slider(const char* id, int& value, int min, int max, TrackSliderOptions options = {});
PICO_API Interaction range_slider(const char* label, float& low, float& high, Range<float> options = {});
PICO_API Interaction range_slider(const char* label, int& low, int& high, Range<int> options = {});
PICO_API Interaction hex_color(const char* label, glm::vec3& value);
PICO_API Interaction hex_color(const char* label, glm::vec4& value);
PICO_API Interaction color(const char* label, glm::vec3& value);
PICO_API Interaction color(const char* label, glm::vec4& value);
struct HdrColorOptions
{
    float min_exposure = -10.f;
    float max_exposure = 10.f;
};
PICO_API Interaction hdr_color(const char* label, glm::vec3& value, HdrColorOptions options = {});
PICO_API Interaction hdr_color(const char* label, glm::vec4& value, HdrColorOptions options = {});
PICO_API Interaction drag(const char* label, int& value, float speed = 1);
PICO_API Interaction drag(const char* label, float& value, DragOptions options = {});
PICO_API Interaction drag(const char* label, glm::vec2& value, DragOptions options = {});
PICO_API Interaction drag(const char* label, glm::vec3& value, DragOptions options = {});
PICO_API Interaction drag(const char* label, glm::vec4& value, DragOptions options = {});
PICO_API Interaction drag(const char* label, glm::quat& value, DragOptions options = {});
PICO_API Interaction dropdown(const char* label, int& index, std::span<const char* const> items);
struct LayerOption
{
    unsigned bit;
    const char* name;
};
PICO_API Interaction layer_mask_dropdown(const char* label, std::uint32_t& mask, std::span<const LayerOption> layers);
struct MultiSelectItem
{
    const char* name;
    std::string_view note{};
    bool selected = false;
    bool locked = false;
};
struct MultiSelectAll
{
    const char* name;
    bool& selected;
};
PICO_API Interaction multi_select_dropdown(const char* label, const char* summary, MultiSelectAll all,
                                           std::span<MultiSelectItem> items);
struct DropdownSearch
{
    std::string query;
    std::vector<int> matches;
    int cursor = 0;
};
PICO_API Interaction searchable_dropdown(const char* label, int& index, std::span<const char* const> items,
                                         DropdownSearch& search);
struct ImageRegion
{
    glm::vec2 min{0.f};
    glm::vec2 max{1.f};
};
PICO_API Interaction image(ImageRef image, glm::vec2 extent, ImageRegion region = {});
struct FittedImageOptions
{
    Length width = fill;
    Length height = fill;
    bool checkerboard = true;
};
PICO_API Interaction fitted_image(const char* id, ImageRef image, FittedImageOptions options = {});
PICO_API void text(std::string_view value, TextOptions options = {});
struct TooltipOptions
{
    const char* title = nullptr;
    const char* icon = nullptr;
    const char* shortcut = nullptr;
};
PICO_API void item_tooltip(TooltipOptions options, std::string_view description);
PICO_API Interaction icon_button(const char* icon, ButtonOptions options = {});
inline auto search(std::string& value)
{
    return input("##search", value, {.placeholder = "Search...", .width = fill, .clearable = true, .search = true});
}
namespace detail
{
PICO_API void property_group(const char* name, void* context, void (*draw)(void*));
}
inline void properties(const char* name, auto&& body)
{
    auto draw = [&] { body(); };
    detail::property_group(name, &draw, [](void* context) { (*static_cast<decltype(draw)*>(context))(); });
}
PICO_API Interaction property(const char* label, bool& value);
inline auto property(const char* label, std::string& value)
{
    return input(label, value);
}
inline auto property(const char* label, auto& value)
{
    return drag(label, value);
}
struct EmptyOptions
{
    const char* icon{};
    std::string_view description{};
    const char* action{};
    bool panel{};
};
PICO_API bool empty(std::string_view title, EmptyOptions options = {});
}
