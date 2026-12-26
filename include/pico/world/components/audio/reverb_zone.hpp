#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/volume_mode.hpp>

namespace pico
{

struct ReverbZone
{
    bool enabled = true;
    VolumeMode mode = VolumeMode::LOCAL_BOX;
    float priority = 0.0f;
    float blend_distance = 1.0f;
    float level = 0.3f;
    float decay_seconds = 1.5f;
    float pre_delay_ms = 20.0f;
    float damping = 0.5f;
};

constexpr auto describe(reflect::TypeTag<ReverbZone>)
{
    using Zone = ReverbZone;
    constexpr auto WHEN_LOCAL = reflect::when("mode", VolumeMode::LOCAL_BOX);
    return reflect::type<Zone>(
        "ReverbZone", {.display_name = "Reverb Zone", .category = component_categories::AUDIO},
        reflect::field<&Zone::enabled>("enabled"),
        reflect::field<&Zone::mode>("mode", {.tooltip = "A local box is sized by the scale of the entity"}),
        reflect::field<&Zone::priority>("priority", {.display_range = {-100.0f, 100.0f}, .display_step = 1.0f}),
        reflect::field<&Zone::blend_distance>(
            "blend_distance", {.display_range = {0.0f, 50.0f}, .display_format = "%.2f m", .shown_when = WHEN_LOCAL}),
        reflect::field<&Zone::level>(
            "level", {.display_range = {0.0f, 1.0f}, .display_format = "%.2f", .tooltip = "How loud the reverb is"}),
        reflect::field<&Zone::decay_seconds>(
            "decay_seconds",
            {.display_range = {0.1f, 10.0f}, .display_format = "%.2f s", .tooltip = "How long sounds ring"}),
        reflect::field<&Zone::pre_delay_ms>("pre_delay_ms",
                                            {.display_range = {0.0f, 200.0f},
                                             .display_format = "%.0f ms",
                                             .tooltip = "Time before the reverb starts. Longer feels larger"}),
        reflect::field<&Zone::damping>("damping", {.display_range = {0.0f, 1.0f},
                                                   .display_format = "%.2f",
                                                   .tooltip = "How much faster high tones die. High for soft rooms"}));
}

}
