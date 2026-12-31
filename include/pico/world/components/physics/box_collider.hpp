#pragma once

#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>
#include <pico/world/components/physics/collider_material.hpp>

namespace pico
{

struct BoxCollider
{
    bool enabled = true;
    bool is_trigger = false;
    CollisionLayer layer;
    bool report_contacts = false;
    Vec3 center{0.0f};
    Vec3 size{1.0f};
    ColliderMaterial material;

    bool operator==(const BoxCollider&) const = default;
};

constexpr auto describe(reflect::TypeTag<BoxCollider>)
{
    return reflect::type<BoxCollider>(
        "BoxCollider", {.display_name = "Box Collider", .category = component_categories::PHYSICS},
        reflect::field<&BoxCollider::enabled>("enabled"),
        reflect::field<&BoxCollider::is_trigger>("is_trigger", {.display_name = "Trigger"}),
        reflect::field<&BoxCollider::layer>("layer"),
        reflect::field<&BoxCollider::report_contacts>("report_contacts", collider_hints::REPORT_CONTACTS),
        reflect::field<&BoxCollider::center>("center", {.display_step = 0.01f}),
        reflect::field<&BoxCollider::size>("size", {.display_step = 0.01f}),
        reflect::field<&BoxCollider::material>("material", {.shown_when = reflect::when_not("is_trigger")}));
}

}
