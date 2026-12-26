#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/gui/core/types.hpp>
#include <pico/gui/drawing.hpp>
#include <string_view>

namespace pico
{
class RenderTexture;
namespace gui
{
enum class ViewportAnchor
{
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight,
    TopCenter,
    BottomCenter
};

enum class ViewportFrameTone
{
    Accent,
    Warning
};

struct ViewportOptions
{
    const RenderTexture* texture = nullptr;
    Length width = fill;
    Length height = fill;
    float overlay_margin = 10.f;
    bool pass_input = true;
    bool allow_left_drag = true;
    bool allow_middle_drag = true;
    bool allow_right_drag = true;
    bool capture_wheel = false;
    bool take_keyboard = false;
    std::string_view empty_label = "No viewport output";
};

struct ViewportOverlayOptions
{
    ViewportAnchor anchor = ViewportAnchor::TopLeft;
    bool framed = true;
    bool interactive = true;
    glm::vec2 offset{};
};

struct ViewportState
{
    glm::vec2 origin{};
    glm::vec2 size{};
    Size pixel_size{};
    glm::vec2 mouse_pos{};
    glm::vec2 mouse_uv{};
    glm::vec2 drag_delta{};
    float wheel = 0.f;
    bool visible = false;
    bool hovered = false;
    bool focused = false;
    bool overlay_hovered = false;
    bool left_clicked = false;
    bool left_double_clicked = false;
    bool right_clicked = false;
    bool middle_clicked = false;
    bool left_dragging = false;
    bool middle_dragging = false;
    bool right_dragging = false;

    [[nodiscard]] bool dragging() const noexcept { return left_dragging || middle_dragging || right_dragging; }

    [[nodiscard]] bool interactive() const noexcept { return (hovered && !overlay_hovered) || dragging(); }
};

namespace detail
{
struct ViewportContext;
PICO_API ViewportContext* begin_viewport(const char* id, ViewportOptions options, ViewportState& state);
PICO_API void end_viewport(ViewportContext* context, ViewportState& state);
PICO_API bool begin_viewport_overlay(ViewportContext* context, ViewportOverlayOptions options);
PICO_API void end_viewport_overlay(ViewportContext* context);
PICO_API void draw_viewport_hud_badge(ViewportContext* context, ViewportAnchor anchor, std::string_view text);
PICO_API void draw_viewport_frame(ViewportContext* context, ViewportFrameTone tone);
PICO_API bool begin_viewport_surface_drop(ViewportContext* context);
PICO_API void end_viewport_surface_drop(ViewportContext* context);
}

class ViewportScope
{
public:
    ViewportScope(detail::ViewportContext* context, const ViewportState& state) noexcept
        : context_(context), state_(state)
    {
    }

    [[nodiscard]] const ViewportState& state() const noexcept { return state_; }
    [[nodiscard]] detail::ViewportContext* context() const noexcept { return context_; }
    [[nodiscard]] Canvas canvas() const noexcept { return {}; }

    void overlay(ViewportOverlayOptions options, auto&& body) const
    {
        if (detail::begin_viewport_overlay(context_, options))
        {
            body();
            detail::end_viewport_overlay(context_);
        }
    }

    void overlay(ViewportAnchor anchor, auto&& body) const { overlay(ViewportOverlayOptions{.anchor = anchor}, body); }

    void hud_badge(ViewportAnchor anchor, std::string_view text) const
    {
        detail::draw_viewport_hud_badge(context_, anchor, text);
    }

    void frame(ViewportFrameTone tone) const { detail::draw_viewport_frame(context_, tone); }

    [[nodiscard]] bool surface_drop_target(auto&& receive) const
    {
        if (!detail::begin_viewport_surface_drop(context_))
            return false;
        receive();
        detail::end_viewport_surface_drop(context_);
        return true;
    }

private:
    detail::ViewportContext* context_;
    const ViewportState& state_;
};

inline ViewportState viewport(const char* id, ViewportOptions options, auto&& draw_overlay)
{
    ViewportState state{};
    if (auto* context = detail::begin_viewport(id, options, state))
    {
        draw_overlay(ViewportScope(context, state));
        detail::end_viewport(context, state);
    }
    return state;
}

inline ViewportState viewport(const char* id, ViewportOptions options = {})
{
    ViewportState state{};
    if (auto* context = detail::begin_viewport(id, options, state))
        detail::end_viewport(context, state);
    return state;
}

inline ViewportState viewport(const RenderTexture& texture)
{
    return viewport("##viewport", ViewportOptions{.texture = &texture});
}
}
}
