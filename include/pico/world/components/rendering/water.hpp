#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/water/water_look.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct Water
{
    bool enabled = true;
    Vec2 size{50.0f};
    WaterLook look;
    RenderLayer layer{};
};

constexpr auto describe(reflect::TypeTag<Water>)
{
    return reflect::type<Water>(
        "Water", {.display_name = "Water", .category = component_categories::ENVIRONMENT},
        reflect::field<&Water::enabled>("enabled"),
        reflect::field<&Water::size>("size", {.display_range = {0.1f, 100000.0f},
                                              .display_step = 0.5f,
                                              .display_format = "%.1f m",
                                              .tooltip = "The surface is flat and lies at the height of the entity"}),
        reflect::field<&Water::look>("look"));
}

}
