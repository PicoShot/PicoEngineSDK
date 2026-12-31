#pragma once

#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>
#include <pico/world/components/physics/collider_material.hpp>

namespace pico
{

struct CapsuleCollider
{
    bool enabled = true;
    bool is_trigger = false;
    CollisionLayer layer;
    bool report_contacts = false;
    Vec3 center{0.0f};
    float radius = 0.5f;
    float height = 2.0f;
    ColliderMaterial material;

    bool operator==(const CapsuleCollider&) const = default;
};

constexpr auto describe(reflect::TypeTag<CapsuleCollider>)
{
    return reflect::type<CapsuleCollider>(
        "CapsuleCollider", {.display_name = "Capsule Collider", .category = component_categories::PHYSICS},
        reflect::field<&CapsuleCollider::enabled>("enabled"),
        reflect::field<&CapsuleCollider::is_trigger>("is_trigger", {.display_name = "Trigger"}),
        reflect::field<&CapsuleCollider::layer>("layer"),
        reflect::field<&CapsuleCollider::report_contacts>("report_contacts", collider_hints::REPORT_CONTACTS),
        reflect::field<&CapsuleCollider::center>("center", {.display_step = 0.01f}),
        reflect::field<&CapsuleCollider::radius>("radius", {.display_step = 0.01f}),
        reflect::field<&CapsuleCollider::height>("height", {.display_step = 0.01f}),
        reflect::field<&CapsuleCollider::material>("material", {.shown_when = reflect::when_not("is_trigger")}));
}

}
