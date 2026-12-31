#pragma once

#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>
#include <pico/world/components/physics/collider_material.hpp>

namespace pico
{

struct SphereCollider
{
    bool enabled = true;
    bool is_trigger = false;
    CollisionLayer layer;
    bool report_contacts = false;
    Vec3 center{0.0f};
    float radius = 0.5f;
    ColliderMaterial material;

    bool operator==(const SphereCollider&) const = default;
};

constexpr auto describe(reflect::TypeTag<SphereCollider>)
{
    return reflect::type<SphereCollider>(
        "SphereCollider", {.display_name = "Sphere Collider", .category = component_categories::PHYSICS},
        reflect::field<&SphereCollider::enabled>("enabled"),
        reflect::field<&SphereCollider::is_trigger>("is_trigger", {.display_name = "Trigger"}),
        reflect::field<&SphereCollider::layer>("layer"),
        reflect::field<&SphereCollider::report_contacts>("report_contacts", collider_hints::REPORT_CONTACTS),
        reflect::field<&SphereCollider::center>("center", {.display_step = 0.01f}),
        reflect::field<&SphereCollider::radius>("radius", {.display_step = 0.01f}),
        reflect::field<&SphereCollider::material>("material", {.shown_when = reflect::when_not("is_trigger")}));
}

}
