#pragma once

#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>

namespace pico
{

struct CharacterController
{
    bool enabled = true;
    CollisionLayer layer;
    bool report_contacts = false;
    Vec3 center{0.0f};
    float radius = 0.35f;
    float height = 1.8f;
    float max_slope = 0.87266463f;
    float step_height = 0.3f;
    float ground_snap = 0.3f;
    float gravity_scale = 1.0f;
    float mass = 75.0f;
    float push_force = 500.0f;

    bool operator==(const CharacterController&) const = default;
};

constexpr auto describe(reflect::TypeTag<CharacterController>)
{
    return reflect::type<CharacterController>(
        "CharacterController", {.display_name = "Character Controller", .category = component_categories::PHYSICS},
        reflect::field<&CharacterController::enabled>("enabled"), reflect::field<&CharacterController::layer>("layer"),
        reflect::field<&CharacterController::report_contacts>("report_contacts",
                                                              {.tooltip = collider_hints::REPORT_CONTACTS_TOOLTIP}),
        reflect::field<&CharacterController::center>("center", {.display_step = 0.01f}),
        reflect::field<&CharacterController::radius>("radius", {.display_step = 0.01f}),
        reflect::field<&CharacterController::height>("height", {.display_step = 0.01f}),
        reflect::field<&CharacterController::max_slope>("max_slope",
                                                        {.display_range = {0.0f, 89.0f}, .angle_degrees = true}),
        reflect::field<&CharacterController::step_height>(
            "step_height", {.display_range = {0.0f, 2.0f}, .display_step = 0.01f, .display_format = "%.2f m"}),
        reflect::field<&CharacterController::ground_snap>(
            "ground_snap", {.display_range = {0.0f, 2.0f}, .display_step = 0.01f, .display_format = "%.2f m"}),
        reflect::field<&CharacterController::gravity_scale>("gravity_scale",
                                                            {.display_range = {-10.0f, 10.0f}, .display_step = 0.05f}),
        reflect::field<&CharacterController::mass>("mass", {.display_step = 0.5f, .display_format = "%.1f kg"}),
        reflect::field<&CharacterController::push_force>("push_force",
                                                         {.display_step = 5.0f, .display_format = "%.0f N"}));
}

}
