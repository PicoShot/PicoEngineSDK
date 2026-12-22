#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct Transform
{
    Vec3 position{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    Vec3 scale{1.0f};

    [[nodiscard]] PICO_API Mat4 matrix() const noexcept;
    [[nodiscard]] PICO_API static Transform from_matrix(const Mat4& matrix) noexcept;
};

constexpr auto describe(reflect::TypeTag<Transform>)
{
    return reflect::type<Transform>(
        "Transform", {.category = component_categories::CORE},
        reflect::field<&Transform::position>("position", {.display_step = 0.05f}),
        reflect::field<&Transform::rotation>("rotation", {.display_step = 0.5f}),
        reflect::field<&Transform::scale>("scale", {.display_range = {0.01f, 100.0f}, .display_step = 0.05f}));
}

}
