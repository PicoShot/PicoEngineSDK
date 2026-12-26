#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/shadows/cascade_atlas.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/render_layers.hpp>

#include <cstdint>

namespace pico::detail
{
struct ShadowLightSetup
{
    Vec3 direction{0.0f, -1.0f, 0.0f};
    float shadow_distance = DEFAULT_SUN_SHADOW_DISTANCE;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
    float penumbra_slope = 0.0f;
    RenderLayerMask layers = ALL_GAME_LAYERS;
    CascadeAtlas atlas;
    std::uint32_t cascade_count = MAX_SHADOW_CASCADES;
    bool active = false;
};

struct CascadeSphere
{
    Vec3 center{0.0f};
    float radius = 0.0f;
};

struct LightAxes
{
    Vec3 right{1.0f, 0.0f, 0.0f};
    Vec3 up{0.0f, 0.0f, 1.0f};
    Vec3 forward{0.0f, -1.0f, 0.0f};
};

[[nodiscard]] PICO_API Vec3 shadow_up_axis(const Vec3& direction) noexcept;

[[nodiscard]] LightAxes light_axes(const Vec3& direction) noexcept;

[[nodiscard]] Mat4 light_projection(const LightAxes& axes, const Vec2& center, float half_width, float near_depth,
                                    float depth_range) noexcept;

[[nodiscard]] float shadow_caster_range(float cascade_radius) noexcept;

[[nodiscard]] PICO_API ShadowLightSetup shadow_light_for(const Camera& camera, ShadowLightSetup light) noexcept;

[[nodiscard]] PICO_API float cascade_distance(std::uint32_t cascade, std::uint32_t cascade_count,
                                              float shadow_distance) noexcept;

[[nodiscard]] PICO_API CascadeSphere visible_sphere(const Camera& camera, float aspect, float start,
                                                    float end) noexcept;

[[nodiscard]] PICO_API GpuShadowCascade fit_view_cascade(const Camera& camera, float aspect,
                                                         const ShadowLightSetup& light, std::uint32_t cascade) noexcept;
}
