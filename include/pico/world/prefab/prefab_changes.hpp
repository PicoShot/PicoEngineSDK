#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/prefab/placed_copy.hpp>
#include <pico/world/prefab/prefab.hpp>
#include <pico/world/serialization/scene_models.hpp>

#include <optional>
#include <string>
#include <vector>

namespace pico
{

class ComponentRegistry;
class JsonWriter;

struct ComponentChange
{
    std::string name;
    std::string json;
    bool added = false;
};

struct EntityChanges
{
    EntityId source;
    std::optional<bool> enabled;
    std::vector<ComponentChange> components;
    std::vector<std::string> removed_components;

    [[nodiscard]] bool empty() const noexcept { return !enabled && components.empty() && removed_components.empty(); }
};

struct PrefabChanges
{
    std::vector<EntityChanges> entities;
    std::vector<EntityId> removed;
};

[[nodiscard]] PICO_API Result<EntityChanges> find_entity_changes(const PlacedCopy& copy, EntityId source,
                                                                 const Prefab& prefab,
                                                                 const ComponentRegistry& registry,
                                                                 const SceneModels& models);
[[nodiscard]] PICO_API Result<PrefabChanges> find_prefab_changes(const PlacedCopy& copy, const Prefab& prefab,
                                                                 const ComponentRegistry& registry,
                                                                 const SceneModels& models);
void write_prefab_changes(JsonWriter& json, const PrefabChanges& changes);

}
