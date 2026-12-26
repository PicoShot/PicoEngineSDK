#pragma once

#include <type_traits>

namespace pico
{

struct BoxCollider;
struct CapsuleCollider;
struct BallJoint;
struct CharacterController;
struct DistanceJoint;
struct FixedJoint;
struct SliderJoint;
struct HingeJoint;
struct MaterialOverride;
struct MeshCollider;
struct MeshRenderer;
struct RigidBody;
struct SphereCollider;
struct Transform;
struct Wheel;

}

namespace pico::detail
{

template <class T> inline constexpr bool engine_managed = false;
template <> inline constexpr bool engine_managed<Transform> = true;

template <class T> inline constexpr bool change_tracked = false;
template <> inline constexpr bool change_tracked<MeshRenderer> = true;
template <> inline constexpr bool change_tracked<MaterialOverride> = true;
template <> inline constexpr bool change_tracked<RigidBody> = true;
template <> inline constexpr bool change_tracked<BoxCollider> = true;
template <> inline constexpr bool change_tracked<SphereCollider> = true;
template <> inline constexpr bool change_tracked<CapsuleCollider> = true;
template <> inline constexpr bool change_tracked<MeshCollider> = true;
template <> inline constexpr bool change_tracked<CharacterController> = true;
template <> inline constexpr bool change_tracked<HingeJoint> = true;
template <> inline constexpr bool change_tracked<DistanceJoint> = true;
template <> inline constexpr bool change_tracked<FixedJoint> = true;
template <> inline constexpr bool change_tracked<BallJoint> = true;
template <> inline constexpr bool change_tracked<SliderJoint> = true;
template <> inline constexpr bool change_tracked<Wheel> = true;

template <class T> inline constexpr bool read_only = engine_managed<T> || change_tracked<T>;
template <class T> using access = std::conditional_t<read_only<T>, const T, T>;

}
