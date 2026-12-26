#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <array>
#include <string_view>

namespace pico
{

struct SsrSettings
{
    static constexpr std::array<std::string_view, 8> REMOVED_FIELDS = {
        "thickness",       "max_distance", "edge_fade",        "max_steps",
        "half_resolution", "spatial_blur", "temporal_enabled", "temporal_weight"};

    bool enabled = true;
    float max_roughness = 0.55f;

    bool operator==(const SsrSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<SsrSettings>)
{
    return reflect::type<SsrSettings>(
        "SsrSettings",
        {.display_name = "Screen-Space Reflections",
         .category = render_settings_categories::LIGHTING,
         .removed_fields = SsrSettings::REMOVED_FIELDS},
        reflect::field<&SsrSettings::enabled>("enabled"),
        reflect::field<&SsrSettings::max_roughness>("max_roughness", {.display_range = {0.08f, 0.9f}}));
}

}
