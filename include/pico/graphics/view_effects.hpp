#pragma once

#include <pico/graphics/ao.hpp>
#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/bloom.hpp>
#include <pico/graphics/color_grading.hpp>
#include <pico/graphics/gi.hpp>
#include <pico/graphics/ground_grid.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/outline.hpp>
#include <pico/graphics/shapes/shape_style.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/ssr.hpp>
#include <pico/graphics/volumetric_fog.hpp>
#include <pico/graphics/wind.hpp>

namespace pico
{

struct ViewEffects
{
    Sky sky{};
    AmbientLight ambient{
        .sky_color = {0.15f, 0.16f, 0.18f},
        .ground_color = {0.08f, 0.08f, 0.08f},
        .intensity = 0.25f,
    };
    WindSettings wind{};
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
    GroundGridSettings ground_grid{};
    OutlineSettings outline{};
    ShapeViewSettings shapes{};

    bool operator==(const ViewEffects&) const = default;
};

}
