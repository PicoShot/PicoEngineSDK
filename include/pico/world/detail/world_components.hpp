#pragma once

#include <pico/graphics/outline.hpp>
#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/scene_id.hpp>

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

struct SceneMember
{
    SceneId scene = SceneId::GAME;
};

struct SavedIdentity
{
    EntityId id;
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

struct Lifetime
{
    float seconds_left = 0.0f;
};

struct DisabledSelf
{
};

struct DisabledInHierarchy
{
};

struct Outlined
{
    OutlineStyle style = OutlineStyle::PRIMARY;
};

template <> inline constexpr bool engine_managed<Hierarchy> = true;
template <> inline constexpr bool engine_managed<SceneMember> = true;
template <> inline constexpr bool engine_managed<SavedIdentity> = true;
template <> inline constexpr bool engine_managed<WorldTransform> = true;
template <> inline constexpr bool engine_managed<TransformDirty> = true;
template <> inline constexpr bool engine_managed<TransformChanged> = true;
template <> inline constexpr bool engine_managed<WatchesTransform> = true;
template <> inline constexpr bool engine_managed<WatchedTransformChanged> = true;
template <> inline constexpr bool engine_managed<PendingDestroy> = true;
template <> inline constexpr bool engine_managed<Lifetime> = true;
template <> inline constexpr bool engine_managed<DisabledSelf> = true;
template <> inline constexpr bool engine_managed<DisabledInHierarchy> = true;
template <> inline constexpr bool engine_managed<Outlined> = true;

}
