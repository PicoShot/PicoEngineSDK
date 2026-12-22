#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct BloomSettings
{
    bool enabled = true;
    float threshold = 1.0f;
    float knee = 0.5f;
    float intensity = 0.25f;
    float scatter = 0.68f;
    float filter_radius = 1.0f;
    float clamp_max = 64.0f;

    bool operator==(const BloomSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<BloomSettings>)
{
    return reflect::type<BloomSettings>(
        "BloomSettings", {.display_name = "HDR Bloom", .category = render_settings_categories::IMAGE},
        reflect::field<&BloomSettings::enabled>("enabled"),
        reflect::field<&BloomSettings::intensity>("intensity", {.display_range = {0.0f, 1.5f}}),
        reflect::field<&BloomSettings::threshold>("threshold", {.display_range = {0.0f, 5.0f}}),
        reflect::field<&BloomSettings::knee>("knee", {.display_name = "Soft Knee", .display_range = {0.0f, 1.0f}}),
        reflect::field<&BloomSettings::scatter>("scatter", {.display_range = {0.1f, 0.95f}}),
        reflect::field<&BloomSettings::filter_radius>("filter_radius", {.display_range = {0.5f, 3.0f}}),
        reflect::field<&BloomSettings::clamp_max>(
            "clamp_max", {.display_name = "Clamp Max", .display_range = {1.0f, 256.0f}, .display_format = "%.0f"}));
}

}
