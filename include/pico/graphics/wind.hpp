#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct WindSettings
{
    float speed = 3.0f;
    float direction_degrees = 45.0f;
    float gustiness = 0.6f;
    float gust_size = 12.0f;

    bool operator==(const WindSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<WindSettings>)
{
    using Settings = WindSettings;
    return reflect::type<Settings>(
        "WindSettings", {.display_name = "Wind", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::speed>("speed", {.display_range = {0.0f, 40.0f},
                                                   .display_step = 0.1f,
                                                   .display_format = "%.1f m/s",
                                                   .tooltip = "Bends grass and every surface shader that uses wind"}),
        reflect::field<&Settings::direction_degrees>("direction_degrees",
                                                     {.display_name = "Direction",
                                                      .display_range = {-180.0f, 180.0f},
                                                      .display_format = "%.0f deg",
                                                      .tooltip = "Where the wind blows to. 0 is +Z, 90 is +X"}),
        reflect::field<&Settings::gustiness>(
            "gustiness",
            {.display_range = {0.0f, 1.0f}, .tooltip = "How much stronger gusts are than the calm between"}),
        reflect::field<&Settings::gust_size>(
            "gust_size", {.display_range = {1.0f, 100.0f}, .display_step = 0.5f, .display_format = "%.1f m"}));
}

}
