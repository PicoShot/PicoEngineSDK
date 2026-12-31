#pragma once

#include <pico/physics/collision_layers.hpp>
#include <pico/physics/collision_mesh.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>
#include <pico/world/components/physics/collider_material.hpp>

namespace pico
{

struct MeshCollider
{
    bool enabled = true;
    bool is_trigger = false;
    CollisionLayer layer;
    bool report_contacts = false;
    bool convex = false;
    ColliderMaterial material;
    CollisionMeshRef mesh;

    bool operator==(const MeshCollider&) const = default;
};

constexpr auto describe(reflect::TypeTag<MeshCollider>)
{
    return reflect::type<MeshCollider>(
        "MeshCollider", {.display_name = "Mesh Collider", .category = component_categories::PHYSICS},
        reflect::field<&MeshCollider::enabled>("enabled"),
        reflect::field<&MeshCollider::is_trigger>("is_trigger", {.display_name = "Trigger"}),
        reflect::field<&MeshCollider::layer>("layer"),
        reflect::field<&MeshCollider::report_contacts>("report_contacts", collider_hints::REPORT_CONTACTS),
        reflect::field<&MeshCollider::convex>("convex", {.shown_when = reflect::when_not("is_trigger")}),
        reflect::field<&MeshCollider::material>("material", {.shown_when = reflect::when_not("is_trigger")}));
}

}
