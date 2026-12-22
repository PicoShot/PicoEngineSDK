#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <entt/entity/entity.hpp>

namespace pico::detail
{

struct Hierarchy
{
    entt::entity parent = entt::null;
    entt::entity first_child = entt::null;
    entt::entity last_child = entt::null;
    entt::entity next_sibling = entt::null;
    entt::entity previous_sibling = entt::null;
};

struct WorldTransform
{
    Mat4 matrix{1.0f};
};

struct TransformDirty
{
};

struct TransformChanged
{
};

struct WatchesTransform
{
};

struct WatchedTransformChanged
{
};

struct PendingDestroy
{
};

struct DisabledSelf
{
};

struct DisabledInHierarchy
{
};

struct Outlined
{
};

template <> inline constexpr bool engine_managed<Hierarchy> = true;
template <> inline constexpr bool engine_managed<WorldTransform> = true;
template <> inline constexpr bool engine_managed<TransformDirty> = true;
template <> inline constexpr bool engine_managed<TransformChanged> = true;
template <> inline constexpr bool engine_managed<WatchesTransform> = true;
template <> inline constexpr bool engine_managed<WatchedTransformChanged> = true;
template <> inline constexpr bool engine_managed<PendingDestroy> = true;
template <> inline constexpr bool engine_managed<DisabledSelf> = true;
template <> inline constexpr bool engine_managed<DisabledInHierarchy> = true;
template <> inline constexpr bool engine_managed<Outlined> = true;

}
