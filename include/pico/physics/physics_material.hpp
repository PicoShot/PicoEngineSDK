#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

inline constexpr std::string_view PHYSICS_MATERIAL_EXTENSION = ".physmat";

struct PhysicsMaterial
{
    float friction = 0.6f;
    float bounciness = 0.0f;
    float density = 1000.0f;

    bool operator==(const PhysicsMaterial&) const = default;
};

class PhysicsMaterialSource
{
public:
    virtual ~PhysicsMaterialSource() = default;

    [[nodiscard]] virtual const PhysicsMaterial* find(AssetId material) = 0;
    [[nodiscard]] virtual std::uint64_t revision() = 0;
};

namespace physics_material_hints
{
inline constexpr reflect::FieldHints FRICTION{.display_range = {0.0f, 2.0f}, .display_step = 0.01f};
inline constexpr reflect::FieldHints BOUNCINESS{.display_range = {0.0f, 1.0f}, .display_step = 0.01f};
inline constexpr reflect::FieldHints DENSITY{.display_step = 10.0f, .display_format = "%.0f kg/m\xC2\xB3"};
}

constexpr auto describe(reflect::TypeTag<PhysicsMaterial>)
{
    return reflect::type<PhysicsMaterial>(
        "PhysicsMaterial", {.display_name = "Physics Material"},
        reflect::field<&PhysicsMaterial::friction>("friction", physics_material_hints::FRICTION),
        reflect::field<&PhysicsMaterial::bounciness>("bounciness", physics_material_hints::BOUNCINESS),
        reflect::field<&PhysicsMaterial::density>("density", physics_material_hints::DENSITY));
}

}
