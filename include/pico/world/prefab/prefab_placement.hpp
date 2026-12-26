#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/serialization/json/json_reader.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/prefab/prefab.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <cstddef>
#include <string_view>
#include <vector>

namespace pico
{
class ComponentRegistry;
}

namespace pico
{

[[nodiscard]] PICO_API SceneBlueprint copy_prefab(const Prefab& prefab, EntityId copy);

}

namespace pico::detail
{

struct SavedPlacement
{
    AssetId prefab;
    JsonObject root;
    JsonValue changes;
    JsonValue removed;

    [[nodiscard]] static Result<SavedPlacement> read(const JsonObject& entity, std::size_t& expected_fields);
    [[nodiscard]] JsonArray change_list() const;
};

struct SavedChange
{
    EntityId source;
    JsonValue enabled;
    JsonObject components;
    JsonArray removed_components;

    [[nodiscard]] static Result<SavedChange> read(const JsonValue& change);
};

[[nodiscard]] Result<> place_prefab(std::vector<SceneBlueprint::Node>& nodes, SceneBlueprint::Node placement,
                                    const Prefab& prefab, const SavedPlacement& saved,
                                    const ComponentRegistry& registry);
[[nodiscard]] Result<> place_missing_prefab(std::vector<SceneBlueprint::Node>& nodes, SceneBlueprint::Node placement,
                                            const SavedPlacement& saved, const ComponentRegistry& registry);

}
