#pragma once

#include <pico/math/types.hpp>
#include <array>

namespace pico::gui::detail
{
struct AxisTip
{
    Vec2 position;
    float depth;
    int index;
};

struct OrientationAxes
{
    OrientationAxes(Vec2 center, float dpi, Quat rotation);
    int pick(Vec2 mouse) const;
    void paint(int hot, bool dragging) const;
    Vec2 center;
    float dpi;
    std::array<AxisTip, 6> tips;
};
}
