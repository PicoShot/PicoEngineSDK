#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

struct SsilvbSettings
{
    bool enabled = false;
    float intensity = 1.0f;
    float radius = 6.0f;
    float thickness = 0.50f;
    float falloff_start = 0.25f;
    float backface_lighting = 0.05f;
    float max_radiance = 24.0f;
    std::uint32_t slice_count = 3;
    std::uint32_t steps_per_slice = 8;
    bool half_resolution = true;
    bool spatial_blur = true;
    bool temporal_enabled = true;
    float temporal_weight = 0.90f;

    bool operator==(const SsilvbSettings&) const = default;
};

enum class VctResolution : std::uint32_t
{
    LOW = 64,
    MEDIUM = 128,
    HIGH = 256,
};

[[nodiscard]] constexpr std::string_view to_string(VctResolution res) noexcept
{
    switch (res)
    {
    case VctResolution::LOW:
        return "Low (64^3)";
    case VctResolution::MEDIUM:
        return "Medium (128^3)";
    case VctResolution::HIGH:
        return "High (256^3)";
    }
    return "Medium (128^3)";
}

enum class VctQuality : std::uint32_t
{
    LOW = 0,
    HIGH = 1,
};

[[nodiscard]] constexpr std::string_view to_string(VctQuality quality) noexcept
{
    switch (quality)
    {
    case VctQuality::LOW:
        return "Low (4 Cones 45 deg)";
    case VctQuality::HIGH:
        return "High (6 Cones 60 deg)";
    }
    return "High (6 Cones 60 deg)";
}

struct VctSettings
{
    bool enabled = false;
    VctResolution resolution = VctResolution::MEDIUM;
    VctQuality quality = VctQuality::HIGH;
    float world_extent = 36.0f;
    float diffuse_intensity = 1.0f;
    float specular_intensity = 1.0f;
    float multi_bounce = 1.0f;
    float sky_light = 1.0f;
    float ao_strength = 1.0f;
    float cone_bias = 1.5f;
    float normal_offset = 1.0f;
    float step_multiplier = 0.5f;
    float max_distance = 22.0f;
    bool interior = false;
    bool specular_enabled = true;
    bool half_resolution = true;
    bool conservative_voxelization = true;

    bool operator==(const VctSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<SsilvbSettings>)
{
    using Settings = SsilvbSettings;
    return reflect::type<Settings>(
        "SsilvbSettings",
        {.display_name = "Screen-Space GI (SSILVB)", .category = render_settings_categories::LIGHTING},
        reflect::field<&Settings::enabled>("enabled"),
        reflect::field<&Settings::intensity>(
            "intensity",
            {.display_name = "Bounce Intensity", .display_range = {0.0f, 2.5f}, .display_format = "%.2fx"}),
        reflect::field<&Settings::radius>(
            "radius", {.display_name = "Search Radius", .display_range = {1.0f, 20.0f}, .display_format = "%.1f m"}),
        reflect::field<&Settings::thickness>(
            "thickness",
            {.display_name = "Occluder Thickness", .display_range = {0.05f, 2.5f}, .display_format = "%.2f m"}),
        reflect::field<&Settings::falloff_start>("falloff_start", {.display_range = {0.0f, 0.9f}}),
        reflect::field<&Settings::backface_lighting>(
            "backface_lighting", {.display_name = "Backface Bounce", .display_range = {0.0f, 0.5f}}),
        reflect::field<&Settings::max_radiance>("max_radiance", {.display_range = {1.0f, 64.0f}}),
        reflect::field<&Settings::slice_count>("slice_count",
                                               {.display_name = "Slices", .display_range = {1.0f, 6.0f}}),
        reflect::field<&Settings::steps_per_slice>("steps_per_slice",
                                                   {.display_name = "Steps / Slice", .display_range = {2.0f, 16.0f}}),
        reflect::field<&Settings::half_resolution>("half_resolution"),
        reflect::field<&Settings::spatial_blur>("spatial_blur", {.display_name = "Spatial Denoise (A-Trous)"}),
        reflect::field<&Settings::temporal_enabled>("temporal_enabled", {.display_name = "Temporal Denoise"}),
        reflect::field<&Settings::temporal_weight>(
            "temporal_weight", {.display_range = {0.5f, 0.96f}, .shown_when = reflect::when("temporal_enabled")}));
}

constexpr auto describe(reflect::TypeTag<VctResolution>)
{
    return reflect::enumeration<VctResolution>("VctResolution", {{VctResolution::LOW, "Low (64^3)"},
                                                                 {VctResolution::MEDIUM, "Medium (128^3)"},
                                                                 {VctResolution::HIGH, "High (256^3)"}});
}

constexpr auto describe(reflect::TypeTag<VctQuality>)
{
    return reflect::enumeration<VctQuality>(
        "VctQuality", {{VctQuality::LOW, "Low (4 Cones 45 deg)"}, {VctQuality::HIGH, "High (6 Cones 60 deg)"}});
}

constexpr auto describe(reflect::TypeTag<VctSettings>)
{
    using Settings = VctSettings;
    return reflect::type<Settings>(
        "VctSettings", {.display_name = "Voxel Cone Tracing", .category = render_settings_categories::LIGHTING},
        reflect::field<&Settings::enabled>("enabled"),
        reflect::field<&Settings::resolution>("resolution", {.display_name = "Grid Resolution"}),
        reflect::field<&Settings::quality>("quality", {.display_name = "Cone Quality"}),
        reflect::field<&Settings::diffuse_intensity>(
            "diffuse_intensity",
            {.display_name = "Diffuse Bounce", .display_range = {0.0f, 4.0f}, .display_format = "%.2fx"}),
        reflect::field<&Settings::multi_bounce>("multi_bounce", {.display_range = {0.0f, 1.0f}}),
        reflect::field<&Settings::sky_light>("sky_light", {.display_range = {0.0f, 2.0f}, .display_format = "%.2fx"}),
        reflect::field<&Settings::ao_strength>("ao_strength",
                                               {.display_name = "Sky Occlusion", .display_range = {0.0f, 1.0f}}),
        reflect::field<&Settings::interior>("interior", {.display_name = "Interior (Block Sky)"}),
        reflect::field<&Settings::world_extent>(
            "world_extent",
            {.display_name = "World Span", .display_range = {10.0f, 80.0f}, .display_format = "%.0f m"}),
        reflect::field<&Settings::max_distance>(
            "max_distance",
            {.display_name = "Max Trace Distance", .display_range = {4.0f, 50.0f}, .display_format = "%.0f m"}),
        reflect::field<&Settings::cone_bias>(
            "cone_bias", {.display_name = "Cone Bias", .display_range = {0.5f, 4.0f}, .display_format = "%.2f vox"}),
        reflect::field<&Settings::normal_offset>("normal_offset",
                                                 {.display_range = {0.0f, 3.0f}, .display_format = "%.2f vox"}),
        reflect::field<&Settings::step_multiplier>("step_multiplier",
                                                   {.display_name = "Step Ratio", .display_range = {0.35f, 1.25f}}),
        reflect::field<&Settings::specular_enabled>("specular_enabled", {.display_name = "Specular Fallback"}),
        reflect::field<&Settings::specular_intensity>("specular_intensity",
                                                      {.display_range = {0.0f, 3.0f},
                                                       .display_format = "%.2fx",
                                                       .shown_when = reflect::when("specular_enabled")}),
        reflect::field<&Settings::half_resolution>("half_resolution"),
        reflect::field<&Settings::conservative_voxelization>("conservative_voxelization"));
}

}
