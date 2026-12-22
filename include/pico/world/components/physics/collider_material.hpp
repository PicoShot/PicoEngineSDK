#pragma once

#include <pico/reflection/describe.hpp>

namespace pico
{

struct ColliderMaterial
{
    float friction = 0.6f;
    float bounciness = 0.0f;
    float density = 1000.0f;

    bool operator==(const ColliderMaterial&) const = default;
};

constexpr auto describe(reflect::TypeTag<ColliderMaterial>)
{
    return reflect::type<ColliderMaterial>(
        "ColliderMaterial", {.display_name = "Material"},
        reflect::field<&ColliderMaterial::friction>("friction", {.display_range = {0.0f, 2.0f}, .display_step = 0.01f}),
        reflect::field<&ColliderMaterial::bounciness>("bounciness",
                                                      {.display_range = {0.0f, 1.0f}, .display_step = 0.01f}),
        reflect::field<&ColliderMaterial::density>("density",
                                                   {.display_step = 10.0f, .display_format = "%.0f kg/m\xC2\xB3"}));
}

}
