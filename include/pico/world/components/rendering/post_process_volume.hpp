#pragma once

#include <pico/graphics/ao.hpp>
#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/bloom.hpp>
#include <pico/graphics/color_grading.hpp>
#include <pico/graphics/gi.hpp>
#include <pico/graphics/ssr.hpp>
#include <pico/graphics/volumetric_fog.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/volume_mode.hpp>

namespace pico
{

struct PostProcessVolume
{
    bool enabled = true;
    VolumeMode mode = VolumeMode::GLOBAL;
    float priority = 0.0f;
    float weight = 1.0f;
    float blend_distance = 1.0f;

    bool override_bloom = false;
    BloomSettings bloom{};

    bool override_exposure = false;
    AutoExposureSettings exposure{};
    float manual_exposure = 1.0f;

    bool override_color_grading = false;
    ColorGradingSettings color_grading{};

    bool override_ao = false;
    AmbientOcclusionSettings ao{};

    bool override_ssr = false;
    SsrSettings ssr{};

    bool override_ssilvb = false;
    SsilvbSettings ssilvb{
        .enabled = true,
    };

    bool override_vct = false;
    VctSettings vct{
        .enabled = true,
    };

    bool override_volumetric_fog = false;
    VolumetricFogSettings volumetric_fog{
        .enabled = true,
    };

    bool operator==(const PostProcessVolume&) const = default;
};

constexpr auto describe(reflect::TypeTag<PostProcessVolume>)
{
    using Vol = PostProcessVolume;
    constexpr auto WHEN_LOCAL = reflect::when("mode", VolumeMode::LOCAL_BOX);
    return reflect::type<Vol>(
        "PostProcessVolume", {.display_name = "Post Process Volume", .category = component_categories::ENVIRONMENT},
        reflect::field<&Vol::enabled>("enabled"), reflect::field<&Vol::mode>("mode"),
        reflect::field<&Vol::priority>("priority", {.display_range = {-100.0f, 100.0f}, .display_step = 1.0f}),
        reflect::field<&Vol::weight>("weight", {.display_range = {0.0f, 1.0f}}),
        reflect::field<&Vol::blend_distance>(
            "blend_distance", {.display_range = {0.0f, 50.0f}, .display_format = "%.2f m", .shown_when = WHEN_LOCAL}),
        reflect::field<&Vol::override_bloom>("override_bloom"),
        reflect::field<&Vol::bloom>("bloom", {.shown_when = reflect::when("override_bloom")}),
        reflect::field<&Vol::override_exposure>("override_exposure"),
        reflect::field<&Vol::exposure>("exposure", {.shown_when = reflect::when("override_exposure")}),
        reflect::field<&Vol::manual_exposure>("manual_exposure", {.display_range = {0.01f, 10.0f},
                                                                  .display_format = "%.2f",
                                                                  .shown_when = reflect::when("override_exposure")}),
        reflect::field<&Vol::override_color_grading>("override_color_grading"),
        reflect::field<&Vol::color_grading>("color_grading", {.shown_when = reflect::when("override_color_grading")}),
        reflect::field<&Vol::override_ao>("override_ao"),
        reflect::field<&Vol::ao>("ao", {.shown_when = reflect::when("override_ao")}),
        reflect::field<&Vol::override_ssr>("override_ssr"),
        reflect::field<&Vol::ssr>("ssr", {.shown_when = reflect::when("override_ssr")}),
        reflect::field<&Vol::override_ssilvb>("override_ssilvb"),
        reflect::field<&Vol::ssilvb>("ssilvb", {.shown_when = reflect::when("override_ssilvb")}),
        reflect::field<&Vol::override_vct>("override_vct"),
        reflect::field<&Vol::vct>("vct", {.shown_when = reflect::when("override_vct")}),
        reflect::field<&Vol::override_volumetric_fog>("override_volumetric_fog"),
        reflect::field<&Vol::volumetric_fog>("volumetric_fog",
                                             {.shown_when = reflect::when("override_volumetric_fog")}));
}

}
