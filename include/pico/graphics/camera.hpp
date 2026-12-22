#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/texture/render_texture.hpp>
#include <pico/math/ray.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class Projection : std::uint8_t
{
    PERSPECTIVE,
    ORTHOGRAPHIC,
};

struct ViewportRect
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 1.0f;
    float height = 1.0f;
};

struct Camera
{
    Vec3 position{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};

    Projection projection = Projection::PERSPECTIVE;
    float vertical_fov = 1.0471976f;
    float orthographic_height = 10.0f;
    float near_plane = 0.1f;
    float far_plane = 1000.0f;

    ViewportRect viewport;
    Vec4 clear_color{0.0f, 0.0f, 0.0f, 1.0f};
    RenderTextureRef target;
    RenderLayerMask visible_layers = DEFAULT_RENDER_LAYERS;

    [[nodiscard]] PICO_API Vec3 forward() const noexcept;
    [[nodiscard]] PICO_API Vec3 right() const noexcept;
    [[nodiscard]] PICO_API Vec3 up() const noexcept;

    [[nodiscard]] PICO_API Mat4 view_matrix() const noexcept;
    [[nodiscard]] PICO_API Mat4 projection_matrix(float aspect) const noexcept;
    [[nodiscard]] PICO_API Ray view_ray(Vec2 uv, float aspect) const noexcept;
};

constexpr auto describe(reflect::TypeTag<Projection>)
{
    return reflect::enumeration<Projection>(
        "Projection", {{Projection::PERSPECTIVE, "Perspective"}, {Projection::ORTHOGRAPHIC, "Orthographic"}});
}

constexpr auto describe(reflect::TypeTag<Camera>)
{
    return reflect::type<Camera>(
        "Camera", {}, reflect::field<&Camera::projection>("projection"),
        reflect::field<&Camera::vertical_fov>("vertical_fov",
                                              {.display_name = "Vertical FOV",
                                               .display_range = {20.0f, 120.0f},
                                               .angle_degrees = true,
                                               .shown_when = reflect::when("projection", Projection::PERSPECTIVE)}),
        reflect::field<&Camera::orthographic_height>(
            "orthographic_height", {.display_name = "Ortho Height",
                                    .display_range = {1.0f, 200.0f},
                                    .display_step = 0.25f,
                                    .shown_when = reflect::when("projection", Projection::ORTHOGRAPHIC)}),
        reflect::field<&Camera::near_plane>("near_plane", {.display_range = {0.001f, 10.0f}, .display_step = 0.01f}),
        reflect::field<&Camera::far_plane>("far_plane", {.display_range = {1.0f, 100000.0f}, .display_step = 1.0f}),
        reflect::field<&Camera::clear_color>("clear_color", {.color = true}));
}

}
