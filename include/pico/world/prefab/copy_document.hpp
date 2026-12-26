#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/prefab/prefab_changes.hpp>
#include <pico/world/serialization/scene.hpp>

namespace pico
{

[[nodiscard]] PICO_API Result<SceneDocument> describe_copy(Entity root, AssetId prefab, const PrefabChanges& changes,
                                                           const ComponentRegistry& registry);
[[nodiscard]] PICO_API Result<SceneDocument> describe_placeholder(Entity placeholder, const ComponentRegistry& registry,
                                                                  const SceneModels& models);

}
