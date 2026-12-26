#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/sky/cloud_sky.hpp>
#include <pico/math/types.hpp>

#include <span>

namespace pico::detail
{

struct GpuDirectionalLight;

struct CloudShadow
{
    static constexpr float EXTENT_METERS = 16000.0f;

    Vec3 viewer{0.0f};
    Vec3 to_light{0.0f, 1.0f, 0.0f};
    float strength = 0.0f;

    [[nodiscard]] bool is_visible() const noexcept { return strength > 0.0f; }
};

[[nodiscard]] CloudShadow cast_cloud_shadow(std::span<GpuDirectionalLight> lights, RenderLayerMask layers,
                                            const CloudSettings& clouds, const Vec3& viewer) noexcept;

}
