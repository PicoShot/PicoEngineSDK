#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

struct SsrSettings
{
    bool enabled = true;
    float max_roughness = 0.55f;
    float thickness = 0.30f;
    float max_distance = 60.0f;
    float edge_fade = 0.12f;
    std::uint32_t max_steps = 48;
    bool temporal_enabled = true;
    float temporal_weight = 0.90f;
    bool spatial_blur = true;
    bool half_resolution = true;

    bool operator==(const SsrSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<SsrSettings>)
{
    return reflect::type<SsrSettings>(
        "SsrSettings", {.display_name = "Screen-Space Reflections", .category = render_settings_categories::LIGHTING},
        reflect::field<&SsrSettings::enabled>("enabled"),
        reflect::field<&SsrSettings::max_roughness>("max_roughness", {.display_range = {0.08f, 0.9f}}),
        reflect::field<&SsrSettings::thickness>("thickness",
                                                {.display_range = {0.05f, 1.5f}, .display_format = "%.2f m"}),
        reflect::field<&SsrSettings::max_distance>("max_distance",
                                                   {.display_range = {5.0f, 120.0f}, .display_format = "%.0f m"}),
        reflect::field<&SsrSettings::max_steps>("max_steps",
                                                {.display_name = "Hi-Z Steps", .display_range = {12.0f, 96.0f}}),
        reflect::field<&SsrSettings::edge_fade>("edge_fade", {.display_range = {0.0f, 0.5f}}),
        reflect::field<&SsrSettings::half_resolution>("half_resolution"),
        reflect::field<&SsrSettings::spatial_blur>("spatial_blur"),
        reflect::field<&SsrSettings::temporal_enabled>("temporal_enabled", {.display_name = "Temporal Denoise"}),
        reflect::field<&SsrSettings::temporal_weight>(
            "temporal_weight", {.display_range = {0.5f, 0.95f}, .shown_when = reflect::when("temporal_enabled")}));
}

}
