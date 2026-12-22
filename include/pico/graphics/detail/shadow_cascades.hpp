#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/render_layers.hpp>

#include <vector>

namespace pico::detail
{
struct ShadowLightSetup
{
    Vec3 direction{0.0f, -1.0f, 0.0f};
    float shadow_distance = 80.0f;
    float shadow_bias = 0.0005f;
    float shadow_normal_bias = 1.5f;
    RenderLayerMask layers = DEFAULT_RENDER_LAYERS;
    bool active = false;
};

[[nodiscard]] PICO_API Vec3 shadow_up_axis(const Vec3& direction) noexcept;

PICO_API void append_view_csm_cascades(std::vector<GpuShadowCascade>& out, const Camera& camera, float aspect,
                                       const ShadowLightSetup& shadow_light);
}
