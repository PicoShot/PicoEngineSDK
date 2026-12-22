#pragma once

#include <pico/gui/transform_gizmo.hpp>
#include <pico/math/types.hpp>

namespace pico::gui::detail
{
constexpr int center_handle = 3;
constexpr int plane_handle = 4;
constexpr float view_ring_radius = 90.f;

inline float cross2(Vec2 a, Vec2 b)
{
    return a.x * b.y - a.y * b.x;
}

struct GizmoHandles
{
    Vec2 center;
    Vec2 axes[3]{};
    TransformMode mode;
    float dpi;

    int pick(Vec2 mouse) const;
    void paint(int highlighted, bool dragging = false) const;
    void feedback(int handle, const TransformDelta& delta, Vec2 start, Vec2 grab, Vec2 u, Vec2 v, bool snap) const;
};
}
