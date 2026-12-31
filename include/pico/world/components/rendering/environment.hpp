#pragma once

#include <pico/graphics/light.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/wind.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct Environment
{
    bool enabled = true;
    SkyMode sky_mode = SkyMode::GRADIENT;
    SkySettings sky{
        .enabled = true,
    };
    PanoramaSkySettings panorama{};
    CubemapSkySettings cubemap{};
    AtmosphereSkySettings atmosphere{};
    CloudSettings clouds{};
    HighCloudSettings high_clouds{};
    StarSettings stars{};
    MoonSettings moon{};
    AmbientLight ambient{};
    WindSettings wind{};

    bool operator==(const Environment&) const = default;
};

constexpr auto describe(reflect::TypeTag<Environment>)
{
    return reflect::type<Environment>(
        "Environment", {.display_name = "Environment", .category = component_categories::ENVIRONMENT},
        reflect::field<&Environment::enabled>("enabled"),
        reflect::field<&Environment::sky_mode>("sky_mode", {.display_name = "Sky Mode"}),
        reflect::field<&Environment::sky>(
            "sky", {.display_name = "Gradient Sky", .shown_when = reflect::when("sky_mode", SkyMode::GRADIENT)}),
        reflect::field<&Environment::panorama>(
            "panorama", {.display_name = "HDRI Panorama", .shown_when = reflect::when("sky_mode", SkyMode::PANORAMA)}),
        reflect::field<&Environment::cubemap>(
            "cubemap", {.display_name = "Cubemap", .shown_when = reflect::when("sky_mode", SkyMode::CUBEMAP)}),
        reflect::field<&Environment::atmosphere>(
            "atmosphere", {.display_name = "Atmosphere", .shown_when = reflect::when("sky_mode", SkyMode::ATMOSPHERE)}),
        reflect::field<&Environment::clouds>(
            "clouds", {.display_name = "Clouds", .shown_when = reflect::when_not("sky_mode", SkyMode::NONE)}),
        reflect::field<&Environment::high_clouds>(
            "high_clouds", {.display_name = "High Clouds", .shown_when = reflect::when_not("sky_mode", SkyMode::NONE)}),
        reflect::field<&Environment::stars>(
            "stars", {.display_name = "Stars", .shown_when = reflect::when_not("sky_mode", SkyMode::NONE)}),
        reflect::field<&Environment::moon>(
            "moon", {.display_name = "Moon", .shown_when = reflect::when_not("sky_mode", SkyMode::NONE)}),
        reflect::field<&Environment::ambient>("ambient", {.display_name = "Ambient Light"}),
        reflect::field<&Environment::wind>("wind", {.display_name = "Wind"}));
}

}
