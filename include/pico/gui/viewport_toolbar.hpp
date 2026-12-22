#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/debug_view.hpp>
#include <pico/gui/viewport.hpp>
#include <string_view>

namespace pico::gui
{
enum class TransformMode
{
    Select,
    Translate,
    Rotate,
    Scale
};

enum class TransformSpace
{
    World,
    Local
};

struct ViewportSnapSettings
{
    bool enabled = false;
    float translate = 0.5f;
    float rotate = 15.f;
    float scale = 0.1f;
};

struct ViewportRenderSettings
{
    DebugViewMode mode = DebugViewMode::LIT;
    bool show_grid = true;
    bool show_gizmos = true;
    bool show_stats = true;
    float camera_speed = 1.f;
};

struct ViewportToolbarState
{
    TransformMode mode = TransformMode::Translate;
    TransformSpace space = TransformSpace::World;
    ViewportSnapSettings snap{};
    ViewportRenderSettings render{};
};

struct ViewportToolbarOptions
{
    bool show_transform = true;
    bool show_space = true;
    bool show_snapping = true;
    bool show_rendering = true;
    bool enable_shortcuts = true;
    bool unified = false;
    ViewportAnchor anchor = ViewportAnchor::TopLeft;
};

[[nodiscard]] PICO_API std::string_view to_string(TransformMode mode) noexcept;
[[nodiscard]] PICO_API std::string_view to_string(TransformSpace space) noexcept;

PICO_API bool viewport_toolbar(const ViewportScope& scope, ViewportToolbarState& state,
                               ViewportToolbarOptions options = {});
}
