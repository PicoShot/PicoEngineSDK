#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

enum class VolumetricFogQuality : std::uint8_t
{
    LOW = 0,
    MEDIUM = 1,
    HIGH = 2,
    ULTRA = 3,
};

[[nodiscard]] constexpr std::string_view to_string(VolumetricFogQuality quality) noexcept
{
    switch (quality)
    {
    case VolumetricFogQuality::LOW:
        return "Low";
    case VolumetricFogQuality::MEDIUM:
        return "Medium";
    case VolumetricFogQuality::HIGH:
        return "High";
    case VolumetricFogQuality::ULTRA:
        return "Ultra";
    }
    return "Unknown";
}

struct VolumetricFogSettings
{
    bool enabled = false;
    VolumetricFogQuality quality = VolumetricFogQuality::HIGH;
    float density = 0.014f;
    float height_density = 0.048f;
    float height_base = 0.0f;
    float height_falloff = 0.35f;
    Vec3 albedo{0.92f, 0.94f, 0.98f};
    float anisotropy = 0.72f;
    float sun_intensity = 1.0f;
    float local_light_intensity = 1.0f;
    float ambient_intensity = 0.28f;
    float near_distance = 0.25f;
    float max_distance = 120.0f;
    float noise_strength = 0.35f;
    float noise_scale = 0.14f;
    float noise_speed = 0.25f;
    bool temporal_enabled = true;
    float temporal_weight = 0.90f;

    bool operator==(const VolumetricFogSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<VolumetricFogQuality>)
{
    return reflect::enumeration<VolumetricFogQuality>("VolumetricFogQuality", {{VolumetricFogQuality::LOW, "Low"},
                                                                               {VolumetricFogQuality::MEDIUM, "Medium"},
                                                                               {VolumetricFogQuality::HIGH, "High"},
                                                                               {VolumetricFogQuality::ULTRA, "Ultra"}});
}

constexpr auto describe(reflect::TypeTag<VolumetricFogSettings>)
{
    using Settings = VolumetricFogSettings;
    return reflect::type<Settings>(
        "VolumetricFogSettings",
        {.display_name = "Volumetric Fog", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&Settings::enabled>("enabled"), reflect::field<&Settings::quality>("quality"),
        reflect::field<&Settings::density>(
            "density", {.display_name = "Base Density", .display_range = {0.0f, 0.1f}, .display_format = "%.4f"}),
        reflect::field<&Settings::height_density>(
            "height_density",
            {.display_name = "Height Fog Density", .display_range = {0.0f, 0.25f}, .display_format = "%.4f"}),
        reflect::field<&Settings::height_base>(
            "height_base",
            {.display_name = "Height Fog Base Y", .display_range = {-5.0f, 10.0f}, .display_format = "%.2f m"}),
        reflect::field<&Settings::height_falloff>(
            "height_falloff", {.display_name = "Height Fog Falloff", .display_range = {0.02f, 2.0f}}),
        reflect::field<&Settings::albedo>("albedo", {.color = true}),
        reflect::field<&Settings::anisotropy>("anisotropy",
                                              {.display_name = "Anisotropy (g)", .display_range = {-0.5f, 0.9f}}),
        reflect::field<&Settings::sun_intensity>("sun_intensity",
                                                 {.display_name = "Sun Scatter", .display_range = {0.0f, 3.0f}}),
        reflect::field<&Settings::local_light_intensity>(
            "local_light_intensity", {.display_name = "Local Light Scatter", .display_range = {0.0f, 3.0f}}),
        reflect::field<&Settings::ambient_intensity>(
            "ambient_intensity", {.display_name = "Ambient Scatter", .display_range = {0.0f, 1.5f}}),
        reflect::field<&Settings::near_distance>("near_distance",
                                                 {.display_range = {0.05f, 2.0f}, .display_format = "%.2f m"}),
        reflect::field<&Settings::max_distance>("max_distance",
                                                {.display_range = {15.0f, 250.0f}, .display_format = "%.0f m"}),
        reflect::field<&Settings::noise_strength>("noise_strength",
                                                  {.display_name = "Mist Noise", .display_range = {0.0f, 1.0f}}),
        reflect::field<&Settings::noise_scale>("noise_scale",
                                               {.display_name = "Mist Scale", .display_range = {0.03f, 0.5f}}),
        reflect::field<&Settings::noise_speed>("noise_speed",
                                               {.display_name = "Mist Drift Speed", .display_range = {0.0f, 2.0f}}),
        reflect::field<&Settings::temporal_enabled>("temporal_enabled", {.display_name = "Temporal Reproject"}),
        reflect::field<&Settings::temporal_weight>(
            "temporal_weight", {.display_range = {0.5f, 0.96f}, .shown_when = reflect::when("temporal_enabled")}));
}

}
