#pragma once

#include <pico/core/result.hpp>
#include <pico/serialization/json/json_writer.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/detail/prefab_components.hpp>
#include <pico/world/prefab/prefab_changes.hpp>
#include <pico/world/serialization/scene_models.hpp>

namespace pico::detail
{

[[nodiscard]] Result<> write_placed_copy(JsonWriter& json, Entity root, AssetId prefab, const PrefabChanges& changes,
                                         const ComponentRegistry& registry);
[[nodiscard]] Result<> write_missing_prefab(JsonWriter& json, const MissingPrefab& missing, Entity placeholder,
                                            const ComponentRegistry& registry, const SceneModels& models);

}
