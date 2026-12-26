#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

namespace pico
{

struct BoxCollider;
struct SphereCollider;
struct CapsuleCollider;
struct CharacterController;

struct BoxShape
{
    Vec3 center{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    Vec3 half_extents{0.5f};
};

struct SphereShape
{
    Vec3 center{0.0f};
    float radius = 0.5f;
};

struct CapsuleShape
{
    Vec3 center{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    float radius = 0.5f;
    float half_segment = 0.5f;
};

struct MeshPlacement
{
    Vec3 center{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    Vec3 scale{1.0f};
};

[[nodiscard]] PICO_API MeshPlacement mesh_collider_placement(const Mat4& transform) noexcept;
[[nodiscard]] PICO_API BoxShape collider_shape(const BoxCollider& collider, const Mat4& transform) noexcept;
[[nodiscard]] PICO_API SphereShape collider_shape(const SphereCollider& collider, const Mat4& transform) noexcept;
[[nodiscard]] PICO_API CapsuleShape collider_shape(const CapsuleCollider& collider, const Mat4& transform) noexcept;
[[nodiscard]] PICO_API CapsuleShape collider_shape(const CharacterController& character,
                                                   const Mat4& transform) noexcept;

}
