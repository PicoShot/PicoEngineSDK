#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/ao.hpp>
#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/bloom.hpp>
#include <pico/graphics/color_grading.hpp>
#include <pico/graphics/gi.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/ssr.hpp>
#include <pico/graphics/view_effects.hpp>
#include <pico/graphics/volumetric_fog.hpp>
#include <pico/math/types.hpp>
#include <pico/world/world.hpp>

namespace pico::detail
{

struct ResolvedSceneEffects
{
    bool has_environment = false;
    Sky sky{};
    AmbientLight ambient{
        .sky_color = {0.15f, 0.16f, 0.18f},
        .ground_color = {0.08f, 0.08f, 0.08f},
        .intensity = 0.25f,
    };
    WindSettings wind{};

    bool has_volumes = false;
    BloomSettings bloom{
        .enabled = false,
    };
    AutoExposureSettings exposure{
        .mode = ExposureMode::MANUAL,
    };
    float manual_exposure = 1.0f;
    ColorGradingSettings color_grading{};
    AmbientOcclusionSettings ao{
        .enabled = false,
    };
    SsrSettings ssr{
        .enabled = false,
    };
    SsilvbSettings ssilvb{
        .enabled = false,
    };
    VctSettings vct{
        .enabled = false,
    };
    VolumetricFogSettings volumetric_fog{
        .enabled = false,
    };

    [[nodiscard]] ViewEffects to_view_effects() const noexcept
    {
        return {.sky = sky,
                .ambient = ambient,
                .wind = wind,
                .bloom = bloom,
                .exposure = exposure,
                .manual_exposure = manual_exposure,
                .color_grading = color_grading,
                .ao = ao,
                .ssr = ssr,
                .ssilvb = ssilvb,
                .vct = vct,
                .volumetric_fog = volumetric_fog};
    }
};

[[nodiscard]] PICO_API ResolvedSceneEffects resolve_scene_effects(World& world, Vec3 camera_position);

}
