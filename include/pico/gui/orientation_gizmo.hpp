#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/viewport.hpp>
#include <pico/math/types.hpp>

namespace pico::gui
{
class PICO_API OrientationGizmo
{
public:
    bool draw(const ViewportScope& scope, Quat& rotation, unsigned target = 0,
              ViewportAnchor anchor = ViewportAnchor::TopRight);

private:
    Vec2 start_{};
    Vec2 end_{};
    Quat initial_{1.f, 0.f, 0.f, 0.f};
    Quat previous_{1.f, 0.f, 0.f, 0.f};
    float elapsed_ = 0.f;
    int frame_ = -1;
    unsigned target_ = 0;
    int pressed_ = -1;
    bool animating_ = false;
    bool dragging_ = false;
};
}
