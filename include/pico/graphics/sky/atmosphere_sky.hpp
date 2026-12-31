#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct AtmosphereSkySettings
{
    float air_density = 1.0f;
    Vec3 air_color{0.1753f, 0.4096f, 1.0f};
    float haze_density = 1.0f;
    float haze_focus = 0.8f;
    float distance_haze = 1.0f;
    float ozone_density = 1.0f;
    Vec3 ground_color{0.3f};
    float altitude = 0.0f;
    float exposure = 0.0f;
    float sun_disk_brightness = 1.0f;
    bool colors_sunlight = true;
    bool operator==(const AtmosphereSkySettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<AtmosphereSkySettings>)
{
    using Settings = AtmosphereSkySettings;
    return reflect::type<Settings>(
        "AtmosphereSkySettings", {.display_name = "Atmosphere", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::air_density>(
            "air_density", {.display_range = {0.0f, 5.0f},
                            .tooltip = "How much air scatters the sunlight. 1 is Earth. More gives redder sunsets"}),
        reflect::field<&Settings::air_color>("air_color",
                                             {.color = true, .tooltip = "The color the air scatters. Blue is Earth"}),
        reflect::field<&Settings::haze_density>(
            "haze_density", {.display_range = {0.0f, 20.0f},
                             .tooltip = "Dust and moisture near the ground. More makes the horizon whiter"}),
        reflect::field<&Settings::haze_focus>(
            "haze_focus", {.display_range = {0.0f, 0.95f}, .tooltip = "How tightly the glow gathers around the sun"}),
        reflect::field<&Settings::distance_haze>(
            "distance_haze", {.display_range = {0.0f, 20.0f},
                              .tooltip = "How soon the air hides far ground. 1 is Earth. More makes small worlds look "
                                         "larger. 0 turns it off"}),
        reflect::field<&Settings::ozone_density>(
            "ozone_density", {.display_range = {0.0f, 5.0f}, .tooltip = "Keeps the sky blue after sunset"}),
        reflect::field<&Settings::ground_color>(
            "ground_color", {.color = true, .tooltip = "The planet's surface seen below the horizon"}),
        reflect::field<&Settings::altitude>("altitude", {.display_range = {0.0f, 50000.0f},
                                                         .display_format = "%.0f m",
                                                         .tooltip = "How high above sea level the scene is"}),
        reflect::field<&Settings::exposure>("exposure", {.display_range = {-8.0f, 8.0f},
                                                         .display_format = "%+.2f EV",
                                                         .tooltip = "Each step up doubles the light of the sky"}),
        reflect::field<&Settings::sun_disk_brightness>(
            "sun_disk_brightness",
            {.display_range = {0.0f, 1.0f}, .tooltip = "The size comes from Angular Size on the directional light"}),
        reflect::field<&Settings::colors_sunlight>(
            "colors_sunlight", {.display_name = "Color Sunlight",
                                .tooltip = "The air also tints and dims the directional light, so it turns orange at "
                                           "sunset and goes out at night"}));
}

}
