#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

enum class AoMode : std::uint32_t
{
    GTAO = 0,
    VBAO = 1,
    CORTAO = 2,
};

[[nodiscard]] constexpr std::string_view to_string(AoMode mode) noexcept
{
    switch (mode)
    {
    case AoMode::GTAO:
        return "GTAO (Horizon)";
    case AoMode::VBAO:
        return "VBAO (Visibility Bitmask)";
    case AoMode::CORTAO:
        return "CORTAO (3D Circular Occluder)";
    }
    return "Unknown";
}

struct AmbientOcclusionSettings
{
    bool enabled = true;
    AoMode mode = AoMode::GTAO;
    float radius = 0.9f;
    float power = 1.4f;
    float thickness = 0.35f;
    std::uint32_t slice_count = 3;
    std::uint32_t steps_per_slice = 4;
    float falloff_start = 0.2f;
    float blur_sharpness = 40.0f;
    bool blur_enabled = true;
    bool half_resolution = true;
    bool temporal_enabled = true;
    float temporal_weight = 0.93f;

    bool operator==(const AmbientOcclusionSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<AoMode>)
{
    return reflect::enumeration<AoMode>("AoMode", {{AoMode::GTAO, "GTAO (Horizon)"},
                                                   {AoMode::VBAO, "VBAO (Visibility Bitmask)"},
                                                   {AoMode::CORTAO, "CORTAO (3D Circular Occluder)"}});
}

constexpr auto describe(reflect::TypeTag<AmbientOcclusionSettings>)
{
    using Settings = AmbientOcclusionSettings;
    return reflect::type<Settings>(
        "AmbientOcclusionSettings",
        {.display_name = "Ambient Occlusion", .category = render_settings_categories::LIGHTING},
        reflect::field<&Settings::enabled>("enabled"),
        reflect::field<&Settings::mode>("mode", {.display_name = "Method"}),
        reflect::field<&Settings::radius>("radius", {.display_range = {0.1f, 3.0f}, .display_format = "%.2f m"}),
        reflect::field<&Settings::power>("power", {.display_range = {0.25f, 4.0f}}),
        reflect::field<&Settings::thickness>("thickness", {.display_range = {0.05f, 2.0f},
                                                           .display_format = "%.2f m",
                                                           .shown_when = reflect::when("mode", AoMode::VBAO)}),
        reflect::field<&Settings::slice_count>("slice_count",
                                               {.display_name = "Slices", .display_range = {1.0f, 6.0f}}),
        reflect::field<&Settings::steps_per_slice>("steps_per_slice",
                                                   {.display_name = "Steps", .display_range = {2.0f, 8.0f}}),
        reflect::field<&Settings::falloff_start>("falloff_start", {.display_range = {0.0f, 0.9f}}),
        reflect::field<&Settings::blur_sharpness>("blur_sharpness", {.display_range = {1.0f, 100.0f}}),
        reflect::field<&Settings::half_resolution>("half_resolution"),
        reflect::field<&Settings::blur_enabled>("blur_enabled", {.display_name = "Spatial Filter"}),
        reflect::field<&Settings::temporal_enabled>("temporal_enabled", {.display_name = "Temporal Denoise"}),
        reflect::field<&Settings::temporal_weight>(
            "temporal_weight", {.display_range = {0.5f, 0.95f}, .shown_when = reflect::when("temporal_enabled")}));
}

}
