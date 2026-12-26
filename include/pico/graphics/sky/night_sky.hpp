#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct StarSettings
{
    bool enabled = false;
    float brightness = 1.0f;
    float amount = 0.5f;
    float size = 1.0f;
    float twinkle = 0.3f;
    float rotation_degrees = 0.0f;
    Vec3 night_glow_color{0.25f, 0.42f, 1.0f};
    float night_glow = 0.02f;
    bool operator==(const StarSettings&) const = default;
};

struct MoonSettings
{
    bool enabled = false;
    float size_degrees = 2.0f;
    float brightness = 1.0f;
    Vec3 color{1.0f, 0.97f, 0.92f};
    bool operator==(const MoonSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<StarSettings>)
{
    using Settings = StarSettings;
    return reflect::type<Settings>(
        "StarSettings", {.display_name = "Stars", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::enabled>(
            "enabled", {.tooltip = "Stars show up when the sky behind them is dark, so they fade out by day"}),
        reflect::field<&Settings::brightness>("brightness",
                                              {.display_range = {0.0f, 10.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::amount>("amount",
                                          {.display_range = {0.0f, 1.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::size>("size",
                                        {.display_range = {0.5f, 5.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::twinkle>("twinkle",
                                           {.display_range = {0.0f, 1.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::rotation_degrees>("rotation_degrees", {.display_name = "Rotation",
                                                                         .display_range = {-180.0f, 180.0f},
                                                                         .display_format = "%.0f deg",
                                                                         .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::night_glow_color>("night_glow_color",
                                                    {.color = true, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::night_glow>(
            "night_glow", {.display_range = {0.0f, 0.2f},
                           .display_format = "%.3f",
                           .shown_when = reflect::when("enabled"),
                           .tooltip = "A faint light from the whole night sky, so nights are not completely black"}));
}

constexpr auto describe(reflect::TypeTag<MoonSettings>)
{
    using Settings = MoonSettings;
    return reflect::type<Settings>(
        "MoonSettings", {.display_name = "Moon", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::enabled>(
            "enabled", {.tooltip = "The moon follows a second, dimmer directional light, which also gives moonlight. "
                                   "Without one it sits opposite the sun"}),
        reflect::field<&Settings::size_degrees>("size_degrees", {.display_name = "Size",
                                                                 .display_range = {0.1f, 20.0f},
                                                                 .display_format = "%.1f deg",
                                                                 .shown_when = reflect::when("enabled"),
                                                                 .tooltip = "The real moon is about 0.5 degrees"}),
        reflect::field<&Settings::brightness>("brightness",
                                              {.display_range = {0.0f, 10.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&Settings::color>("color", {.color = true, .shown_when = reflect::when("enabled")}));
}

}
