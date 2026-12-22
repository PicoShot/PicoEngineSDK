#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/viewport_toolbar.hpp>
#include <pico/world/components/core/transform.hpp>

namespace pico
{
struct Camera;

namespace gui
{
struct TransformDelta
{
    Vec3 translation{};
    float axis_distance = 0.f;
    float degrees = 0.f;
    Vec3 scale_factor{1.f};
};

class PICO_API TransformGizmo
{
public:
    bool draw(const ViewportScope& scope, const Camera& camera, const ViewportToolbarState& tools, Transform& local,
              const Mat4& parent = Mat4(1.f), unsigned target = 0);

    [[nodiscard]] bool dragging() const noexcept { return handle_ >= 0; }

    [[nodiscard]] const TransformDelta& delta() const noexcept { return delta_; }

private:
    Transform drag_value(const Camera& camera, const ViewportToolbarState& tools, const Mat3& inverse, Vec2 mouse,
                         float radius);

    TransformDelta delta_{};
    Vec2 travel_{};
    Vec2 grab_{};
    Vec3 second_axis_{};
    float second_slope_ = 0.f;
    Transform start_{};
    Vec2 pointer_{};
    Vec2 center_{};
    Vec2 direction_{};
    Vec2 tangent_{};
    Vec3 axis_{};
    float depth_slope_ = 0.f;
    float angle_ = 0.f;
    float units_per_pixel_ = 0.f;
    int handle_ = -1;
    int frame_ = -1;
    unsigned target_ = 0;
    TransformMode mode_ = TransformMode::Select;
};
}
}
