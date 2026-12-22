#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/shapes/detail/gpu_shapes.hpp>
#include <pico/graphics/shapes/detail/shape_list.hpp>
#include <pico/graphics/shapes/shape_style.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <span>

namespace pico
{

class PICO_API SceneCanvas
{
public:
    void line(const Vec3& start, const Vec3& end, const ShapeStyle& style = {});
    void polyline(std::span<const Vec3> points, const ShapeStyle& style = {});
    void point(const Vec3& position, float diameter_points, const ShapeStyle& style = {});
    void arrow(const Vec3& start, const Vec3& end, const ShapeStyle& style = {});
    void axes(const Mat4& transform, float length, const ShapeStyle& style = {});
    void circle(const Vec3& center, const Vec3& normal, float radius, const ShapeStyle& style = {});
    void arc(const Vec3& center, const Vec3& from, const Vec3& normal, float angle, const ShapeStyle& style = {});
    void frustum(const Camera& camera, float aspect, const ShapeStyle& style = {});

    void wire_box(const Mat4& transform, const Vec3& half_extents, const ShapeStyle& style = {});
    void wire_sphere(const Vec3& center, float radius, const ShapeStyle& style = {});
    void wire_capsule(const Mat4& transform, float radius, float half_height, const ShapeStyle& style = {});
    void wire_cylinder(const Mat4& transform, float radius, float half_height, const ShapeStyle& style = {});
    void wire_cone(const Vec3& apex, const Vec3& axis, float radius, const ShapeStyle& style = {});

    void solid_triangle(const Vec3& a, const Vec3& b, const Vec3& c, const ShapeStyle& style = {});
    void solid_box(const Mat4& transform, const Vec3& half_extents, const ShapeStyle& style = {});
    void solid_sphere(const Vec3& center, float radius, const ShapeStyle& style = {});
    void solid_capsule(const Mat4& transform, float radius, float half_height, const ShapeStyle& style = {});
    void solid_cylinder(const Mat4& transform, float radius, float half_height, const ShapeStyle& style = {});
    void solid_cone(const Vec3& apex, const Vec3& axis, float radius, const ShapeStyle& style = {});

    void clear() noexcept;
    void finish_frame(float delta_seconds);
    [[nodiscard]] ShapeChannelMask used_channels() const noexcept;

    [[nodiscard]] std::span<const detail::GpuLine> lines() const noexcept { return lines_.shapes(); }
    [[nodiscard]] std::span<const detail::GpuTriangle> triangles() const noexcept { return triangles_.shapes(); }
    [[nodiscard]] std::span<const detail::GpuShapeInstance> wires(detail::WireShape shape) const noexcept
    {
        return wires_[static_cast<std::size_t>(shape)].shapes();
    }
    [[nodiscard]] std::span<const detail::GpuShapeInstance> solids(detail::SolidShape shape) const noexcept
    {
        return solids_[static_cast<std::size_t>(shape)].shapes();
    }

private:
    void add_line(const Vec3& start, const Vec3& end, std::uint32_t color, std::uint32_t style, float seconds);
    void add_wire(detail::WireShape shape, const Mat4& world, const ShapeStyle& style, float extrusion = 0.0f);
    void add_solid(detail::SolidShape shape, const Mat4& world, const ShapeStyle& style, float extrusion = 0.0f);
    template <class Visit> void each_list(Visit&& visit);

    detail::ShapeList<detail::GpuLine> lines_;
    detail::ShapeList<detail::GpuTriangle> triangles_;
    std::array<detail::ShapeList<detail::GpuShapeInstance>, detail::WIRE_SHAPE_COUNT> wires_;
    std::array<detail::ShapeList<detail::GpuShapeInstance>, detail::SOLID_SHAPE_COUNT> solids_;
};

}
