#pragma once

#include <pico/graphics/light.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/math/types.hpp>

#include <span>

namespace pico::detail
{

struct SkyLight
{
    Vec3 to_light{0.0f, 1.0f, 0.0f};
    Vec3 color{1.0f};
    float intensity = 0.0f;
    float angular_size = 0.0f;

    [[nodiscard]] Vec3 light() const noexcept { return color * intensity; }
};

struct SkyLights
{
    SkyLight sun;
    SkyLight moon;
};

[[nodiscard]] SkyLights light_through_sky(std::span<DirectionalLightDesc> lights, RenderLayerMask layers,
                                          const Sky& sky) noexcept;

}
