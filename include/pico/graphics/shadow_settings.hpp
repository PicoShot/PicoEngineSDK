#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t UNLIMITED_SHADOW_DISTANCE = 0;

struct ShadowSettings
{
    bool enabled = true;
    bool contact_shadows = true;
    bool soft_shadows = false;
    bool cache_far_cascades = true;
    std::uint32_t cascade_count = MAX_SHADOW_CASCADES;
    std::uint32_t cascade_resolution = 2048;
    std::uint32_t local_resolution = 1024;
    std::uint32_t max_distance = UNLIMITED_SHADOW_DISTANCE;

    bool operator==(const ShadowSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<ShadowSettings>)
{
    return reflect::type<ShadowSettings>(
        "ShadowSettings", {.display_name = "Shadows", .category = render_settings_categories::LIGHTING},
        reflect::field<&ShadowSettings::enabled>("enabled"),
        reflect::field<&ShadowSettings::soft_shadows>("soft_shadows", {.shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::cache_far_cascades>("cache_far_cascades",
                                                            {.shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::contact_shadows>("contact_shadows", {.shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::cascade_count>(
            "cascade_count", {.display_range = {1.0f, 4.0f}, .shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::cascade_resolution>("cascade_resolution",
                                                            {.display_range = {256.0f, 4096.0f},
                                                             .display_step = 256.0f,
                                                             .display_format = "%d px",
                                                             .shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::local_resolution>("local_resolution",
                                                          {.display_name = "Point and Spot Resolution",
                                                           .display_range = {128.0f, 2048.0f},
                                                           .display_step = 128.0f,
                                                           .display_format = "%d px",
                                                           .shown_when = reflect::when("enabled")}),
        reflect::field<&ShadowSettings::max_distance>("max_distance", {.display_name = "Max Distance (0 = No Limit)",
                                                                       .display_range = {0.0f, 1000.0f},
                                                                       .display_format = "%d m",
                                                                       .shown_when = reflect::when("enabled")}));
}

[[nodiscard]] PICO_API float limit_shadow_distance(float distance, std::uint32_t maximum) noexcept;

[[nodiscard]] PICO_API ShadowSettings clamped(ShadowSettings settings) noexcept;

}
