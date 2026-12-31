#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/water/water_look.hpp>

namespace pico
{

struct TerrainPathWater
{
    bool enabled = false;
    float level = 0.4f;
    float flow_speed = 0.8f;
    WaterLook look;

    bool operator==(const TerrainPathWater&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainPathWater>)
{
    using Water = TerrainPathWater;
    constexpr auto WHEN_ENABLED = reflect::when("enabled");
    return reflect::type<Water>(
        "TerrainPathWater", {.display_name = "Water"},
        reflect::field<&Water::enabled>("enabled", {.display_name = "Fill With Water",
                                                    .tooltip = "Lets water flow down to the lower end of the path"}),
        reflect::field<&Water::level>("level", {.display_range = {-2.0f, 20.0f},
                                                .display_step = 0.01f,
                                                .display_format = "%.2f m",
                                                .shown_when = WHEN_ENABLED,
                                                .tooltip = "How far the water stays below the path"}),
        reflect::field<&Water::flow_speed>("flow_speed", {.display_range = {0.0f, 10.0f},
                                                          .display_step = 0.05f,
                                                          .display_format = "%.2f m/s",
                                                          .shown_when = WHEN_ENABLED}),
        reflect::field<&Water::look>("look", {.shown_when = WHEN_ENABLED}));
}

}
