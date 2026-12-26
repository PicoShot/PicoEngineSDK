#pragma once

#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct Wheel
{
    bool enabled = true;
    CollisionLayer layer;
    float radius = 0.35f;
    float width = 0.2f;
    float mass = 20.0f;
    float spring_travel = 0.1f;
    float spring_frequency = 1.8f;
    float spring_damping = 0.5f;
    float forward_grip = 1.2f;
    float sideways_grip = 1.2f;
    float rolling_resistance = 0.015f;

    bool operator==(const Wheel&) const = default;
};

namespace wheel_hints
{
inline constexpr reflect::FieldHints SIZE{
    .display_range = {0.01f, 5.0f}, .display_step = 0.01f, .display_format = "%.2f m"};
inline constexpr reflect::FieldHints GRIP{.display_range = {0.0f, 4.0f}, .display_step = 0.01f};
}

constexpr auto describe(reflect::TypeTag<Wheel>)
{
    return reflect::type<Wheel>(
        "Wheel", {.category = component_categories::PHYSICS, .remembered_with_transform = true},
        reflect::field<&Wheel::enabled>("enabled"), reflect::field<&Wheel::layer>("layer"),
        reflect::field<&Wheel::radius>("radius", wheel_hints::SIZE),
        reflect::field<&Wheel::width>("width", wheel_hints::SIZE),
        reflect::field<&Wheel::mass>(
            "mass", {.display_range = {0.1f, 1000.0f}, .display_step = 0.5f, .display_format = "%.1f kg"}),
        reflect::field<&Wheel::spring_travel>(
            "spring_travel", {.display_range = {0.0f, 2.0f}, .display_step = 0.005f, .display_format = "%.3f m"}),
        reflect::field<&Wheel::spring_frequency>(
            "spring_frequency", {.display_range = {0.1f, 20.0f}, .display_step = 0.05f, .display_format = "%.2f Hz"}),
        reflect::field<&Wheel::spring_damping>("spring_damping",
                                               {.display_range = {0.0f, 2.0f}, .display_step = 0.01f}),
        reflect::field<&Wheel::forward_grip>("forward_grip", wheel_hints::GRIP),
        reflect::field<&Wheel::sideways_grip>("sideways_grip", wheel_hints::GRIP),
        reflect::field<&Wheel::rolling_resistance>(
            "rolling_resistance", {.display_range = {0.0f, 1.0f}, .display_step = 0.001f, .display_format = "%.3f"}));
}

}
