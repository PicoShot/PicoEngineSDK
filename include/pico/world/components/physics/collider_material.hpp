#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/physics/physics_material.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct ColliderMaterial
{
    AssetRef<PhysicsMaterial> preset;
    float friction = 0.6f;
    float bounciness = 0.0f;
    float density = 1000.0f;

    bool operator==(const ColliderMaterial&) const = default;
};

constexpr auto describe(reflect::TypeTag<ColliderMaterial>)
{
    constexpr auto own_value = [](reflect::FieldHints hints)
    {
        hints.shown_when = reflect::when_not("preset");
        return hints;
    };
    return reflect::type<ColliderMaterial>(
        "ColliderMaterial", {.display_name = "Material"},
        reflect::field<&ColliderMaterial::preset>("preset", {.display_name = "Physics Material"}),
        reflect::field<&ColliderMaterial::friction>("friction", own_value(physics_material_hints::FRICTION)),
        reflect::field<&ColliderMaterial::bounciness>("bounciness", own_value(physics_material_hints::BOUNCINESS)),
        reflect::field<&ColliderMaterial::density>("density", own_value(physics_material_hints::DENSITY)));
}

}
