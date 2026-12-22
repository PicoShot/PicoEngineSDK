#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/viewport.hpp>
#include <string_view>

namespace pico::gui
{
struct DetachableOverlayState
{
    ViewportAnchor anchor = ViewportAnchor::TopLeft;
    glm::vec2 position{};
    bool detached = false;
    bool collapsed = false;
    bool pinned = false;
    bool visible = true;
};

struct DetachableOverlayOptions
{
    const char* icon = nullptr;
    bool movable = true;
    bool collapsible = true;
    bool pinnable = true;
    bool closable = false;
    bool fade_when_unpinned = true;
    float snap_distance = 24.f;
    float min_width = 0.f;
};

namespace detail
{
PICO_API bool begin_detachable_overlay(ViewportContext* context, const char* id, std::string_view title,
                                       DetachableOverlayState& state, DetachableOverlayOptions options);
PICO_API void end_detachable_overlay(ViewportContext* context, DetachableOverlayState& state);
}

inline bool detachable_overlay(const ViewportScope& scope, const char* id, std::string_view title,
                               DetachableOverlayState& state, DetachableOverlayOptions options, auto&& body)
{
    if (!detail::begin_detachable_overlay(scope.context(), id, title, state, options))
        return false;
    body();
    detail::end_detachable_overlay(scope.context(), state);
    return true;
}

inline bool detachable_overlay(const ViewportScope& scope, const char* id, std::string_view title,
                               DetachableOverlayState& state, auto&& body)
{
    return detachable_overlay(scope, id, title, state, {}, body);
}
}
