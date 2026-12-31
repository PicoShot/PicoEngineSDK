#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct CloudSettings
{
    bool enabled = false;
    float coverage = 0.5f;
    float density = 1.0f;
    float altitude = 2000.0f;
    float thickness = 600.0f;
    float scale = 1.0f;
    float detail = 1.0f;
    float raggedness = 0.5f;
    float wind_speed = 12.0f;
    float wind_direction_degrees = 45.0f;
    float visibility = 60.0f;
    float shadow_strength = 1.0f;
    Vec3 tint{1.0f};
    bool operator==(const CloudSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<CloudSettings>)
{
    using Settings = CloudSettings;
    constexpr auto WHEN_ENABLED = reflect::when("enabled");
    return reflect::type<Settings>(
        "CloudSettings", {.display_name = "Clouds", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::enabled>("enabled"),
        reflect::field<&Settings::coverage>("coverage", {.display_range = {0.0f, 1.0f},
                                                         .shown_when = WHEN_ENABLED,
                                                         .tooltip = "How much of the sky the clouds fill"}),
        reflect::field<&Settings::density>("density",
                                           {.display_range = {0.0f, 4.0f},
                                            .shown_when = WHEN_ENABLED,
                                            .tooltip = "Low is thin and see-through, high is heavy and dark"}),
        reflect::field<&Settings::altitude>(
            "altitude", {.display_range = {200.0f, 12000.0f}, .display_format = "%.0f m", .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::thickness>(
            "thickness", {.display_range = {50.0f, 3000.0f}, .display_format = "%.0f m", .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::scale>("scale", {.display_range = {0.1f, 5.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::detail>("detail", {.display_range = {0.0f, 2.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::raggedness>(
            "raggedness", {.display_range = {0.0f, 1.0f},
                           .shown_when = WHEN_ENABLED,
                           .tooltip = "How torn the edges are, with loose scraps around the clouds"}),
        reflect::field<&Settings::wind_speed>(
            "wind_speed", {.display_range = {0.0f, 200.0f}, .display_format = "%.0f m/s", .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::wind_direction_degrees>("wind_direction_degrees",
                                                          {.display_name = "Wind Direction",
                                                           .display_range = {-180.0f, 180.0f},
                                                           .display_format = "%.0f deg",
                                                           .shown_when = WHEN_ENABLED,
                                                           .tooltip = "Where the clouds move to. 0 is +Z, 90 is +X"}),
        reflect::field<&Settings::visibility>("visibility", {.display_range = {5.0f, 200.0f},
                                                             .display_format = "%.0f km",
                                                             .shown_when = WHEN_ENABLED,
                                                             .tooltip = "How far away the clouds fade into the sky"}),
        reflect::field<&Settings::shadow_strength>(
            "shadow_strength", {.display_range = {0.0f, 1.0f},
                                .shown_when = WHEN_ENABLED,
                                .tooltip = "How much the clouds block the light of the sun or moon"}),
        reflect::field<&Settings::tint>("tint", {.color = true, .shown_when = WHEN_ENABLED}));
}

}
