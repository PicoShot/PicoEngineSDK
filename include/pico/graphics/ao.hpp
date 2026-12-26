#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <array>
#include <string_view>

namespace pico
{

struct AmbientOcclusionSettings
{
    static constexpr std::array<std::string_view, 10> REMOVED_FIELDS = {
        "slice_count",     "steps_per_slice",  "falloff_start",   "blur_sharpness", "blur_enabled",
        "half_resolution", "temporal_enabled", "temporal_weight", "mode",           "thickness"};

    bool enabled = true;
    float radius = 0.9f;
    float power = 1.4f;

    bool operator==(const AmbientOcclusionSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<AmbientOcclusionSettings>)
{
    using Settings = AmbientOcclusionSettings;
    return reflect::type<Settings>(
        "AmbientOcclusionSettings",
        {.display_name = "Ambient Occlusion",
         .category = render_settings_categories::LIGHTING,
         .removed_fields = Settings::REMOVED_FIELDS},
        reflect::field<&Settings::enabled>("enabled"),
        reflect::field<&Settings::radius>("radius", {.display_range = {0.1f, 3.0f}, .display_format = "%.2f m"}),
        reflect::field<&Settings::power>("power", {.display_range = {0.25f, 4.0f}}));
}

}
