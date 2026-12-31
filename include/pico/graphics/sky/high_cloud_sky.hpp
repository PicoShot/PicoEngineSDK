#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct HighCloudSettings
{
    bool enabled = false;
    float coverage = 0.5f;
    float density = 1.0f;
    float streaks = 0.7f;
    float altitude = 8000.0f;
    float scale = 1.0f;
    float wind_speed = 25.0f;
    float wind_direction_degrees = 60.0f;
    bool operator==(const HighCloudSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<HighCloudSettings>)
{
    using Settings = HighCloudSettings;
    constexpr auto WHEN_ENABLED = reflect::when("enabled");
    return reflect::type<Settings>(
        "HighCloudSettings", {.display_name = "High Clouds", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::enabled>("enabled", {.tooltip = "Thin white streaks of ice far above the clouds"}),
        reflect::field<&Settings::coverage>("coverage", {.display_range = {0.0f, 1.0f},
                                                         .shown_when = WHEN_ENABLED,
                                                         .tooltip = "How much of the sky the high clouds fill"}),
        reflect::field<&Settings::density>("density", {.display_range = {0.0f, 4.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::streaks>("streaks",
                                           {.display_range = {0.0f, 1.0f},
                                            .shown_when = WHEN_ENABLED,
                                            .tooltip = "Low is a soft veil, high is long lines pulled by the wind"}),
        reflect::field<&Settings::altitude>(
            "altitude", {.display_range = {3000.0f, 14000.0f}, .display_format = "%.0f m", .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::scale>("scale", {.display_range = {0.1f, 5.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::wind_speed>(
            "wind_speed", {.display_range = {0.0f, 200.0f}, .display_format = "%.0f m/s", .shown_when = WHEN_ENABLED}),
        reflect::field<&Settings::wind_direction_degrees>(
            "wind_direction_degrees", {.display_name = "Wind Direction",
                                       .display_range = {-180.0f, 180.0f},
                                       .display_format = "%.0f deg",
                                       .shown_when = WHEN_ENABLED,
                                       .tooltip = "Where the high clouds move to. The streaks follow it"}));
}

}
