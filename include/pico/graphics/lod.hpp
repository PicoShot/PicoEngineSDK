#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t MAX_MESH_LODS = 8;
inline constexpr std::uint32_t MAX_MESH_PARTS = 64;

struct LodSettings
{
    bool enabled = true;
    float pixel_error_threshold = 1.5f;
    float shadow_error_multiplier = 2.5f;
    std::int32_t force_lod = -1;
};

constexpr auto describe(reflect::TypeTag<LodSettings>)
{
    return reflect::type<LodSettings>(
        "LodSettings", {.display_name = "Mesh LODs", .category = render_settings_categories::GEOMETRY},
        reflect::field<&LodSettings::enabled>("enabled"),
        reflect::field<&LodSettings::pixel_error_threshold>(
            "pixel_error_threshold",
            {.display_name = "Pixel Error", .display_range = {0.25f, 16.0f}, .display_format = "%.2f px"}),
        reflect::field<&LodSettings::shadow_error_multiplier>(
            "shadow_error_multiplier",
            {.display_name = "Shadow LOD Multiplier", .display_range = {1.0f, 6.0f}, .display_format = "%.2fx"}),
        reflect::field<&LodSettings::force_lod>("force_lod", {.hidden = true}));
}

}
