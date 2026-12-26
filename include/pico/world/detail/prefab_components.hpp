#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/world/detail/component_access.hpp>
#include <pico/world/entity_id.hpp>

#include <entt/entity/entity.hpp>

#include <string>

namespace pico::detail
{

struct PrefabInstance
{
    AssetId prefab;
};

struct PrefabMember
{
    entt::entity root = entt::null;
    EntityId source;
};

struct MissingPrefab
{
    AssetId prefab;
    std::string changes;
    std::string removed;
};

struct LostParent
{
    EntityId source;
};

template <> inline constexpr bool engine_managed<PrefabInstance> = true;
template <> inline constexpr bool engine_managed<PrefabMember> = true;
template <> inline constexpr bool engine_managed<MissingPrefab> = true;
template <> inline constexpr bool engine_managed<LostParent> = true;

}
