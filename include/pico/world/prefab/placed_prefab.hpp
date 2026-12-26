#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>

namespace pico
{

[[nodiscard]] PICO_API Entity find_prefab_root(const Entity& entity);
[[nodiscard]] PICO_API bool is_prefab_root(const Entity& entity);
[[nodiscard]] PICO_API AssetId find_placed_prefab(const Entity& entity);
[[nodiscard]] PICO_API EntityId find_prefab_source(const Entity& entity);
[[nodiscard]] PICO_API AssetId find_missing_prefab(const Entity& entity);
[[nodiscard]] PICO_API EntityId find_saved_id(const Entity& entity);

}
