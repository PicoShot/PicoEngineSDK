#pragma once

#include <pico/graphics/light.hpp>
#include <pico/graphics/shadow_settings.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

struct CameraShadowSettings
{
    bool enabled = true;
    std::uint32_t max_distance = UNLIMITED_SHADOW_DISTANCE;
    std::uint32_t max_cascades = MAX_SHADOW_CASCADES;

    bool operator==(const CameraShadowSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<CameraShadowSettings>)
{
    return reflect::type<CameraShadowSettings>(
        "CameraShadowSettings", {.display_name = "Sun Shadows"},
        reflect::field<&CameraShadowSettings::enabled>("enabled"),
        reflect::field<&CameraShadowSettings::max_distance>("max_distance",
                                                            {.display_name = "Max Distance (0 = No Limit)",
                                                             .display_range = {0.0f, 1000.0f},
                                                             .display_format = "%d m",
                                                             .shown_when = reflect::when("enabled")}),
        reflect::field<&CameraShadowSettings::max_cascades>(
            "max_cascades", {.display_range = {1.0f, 4.0f}, .shown_when = reflect::when("enabled")}));
}

}
