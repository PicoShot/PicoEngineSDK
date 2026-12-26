#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct SkySettings
{
    bool enabled = false;
    Vec3 zenith_color{0.07f, 0.22f, 0.58f};
    Vec3 horizon_color{0.55f, 0.70f, 0.88f};
    Vec3 ground_color{0.11f, 0.10f, 0.09f};
    float intensity = 1.0f;
    float sun_disk_intensity = 12.0f;
    float sun_disk_size = 0.025f;
    bool operator==(const SkySettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<SkySettings>)
{
    return reflect::type<SkySettings>(
        "SkySettings", {.display_name = "Sky", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&SkySettings::enabled>("enabled"),
        reflect::field<&SkySettings::zenith_color>("zenith_color", {.color = true}),
        reflect::field<&SkySettings::horizon_color>("horizon_color", {.color = true}),
        reflect::field<&SkySettings::ground_color>("ground_color", {.color = true}),
        reflect::field<&SkySettings::intensity>("intensity", {.display_range = {0.0f, 4.0f}}),
        reflect::field<&SkySettings::sun_disk_intensity>("sun_disk_intensity", {.display_range = {0.0f, 50.0f}}),
        reflect::field<&SkySettings::sun_disk_size>("sun_disk_size",
                                                    {.display_range = {0.001f, 0.1f}, .display_format = "%.3f"}));
}

}
