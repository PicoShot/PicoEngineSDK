#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/serialization/mesh_renderer_reference.hpp>
#include <pico/world/serialization/scene_models.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace pico
{

class PrefabSource;
struct SceneBlueprint;

struct BrokenEntityLink
{
    std::size_t node = 0;
    std::string component;
    std::string field;
    entt::entity target = entt::null;
};

struct SceneDocument
{
    AssetId id;
    bool prefab = false;
    std::string json;
    std::vector<AssetId> dependencies;
    std::vector<AssetId> material_dependencies;
    std::vector<AssetId> prefab_dependencies;
    std::vector<MeshRendererReference> mesh_renderers;
    std::vector<entt::entity> source_entities;
    std::vector<BrokenEntityLink> broken_links;
};

enum class EntityIdentity : std::uint8_t
{
    NEW,
    SAME_AS_SOURCE,
};

struct PrefabPlacement
{
    const SceneDocument& document;
    Entity parent;
};

[[nodiscard]] PICO_API Result<SceneDocument> parse_scene(std::string json);
[[nodiscard]] PICO_API Result<SceneDocument> serialize_scene(World& world, AssetId id,
                                                             const ComponentRegistry& registry,
                                                             const SceneModels& models = {},
                                                             PrefabSource* prefabs = nullptr);
[[nodiscard]] PICO_API Result<SceneDocument> serialize_prefab(Entity root, AssetId id,
                                                              const ComponentRegistry& registry,
                                                              const SceneModels& models = {},
                                                              PrefabSource* prefabs = nullptr);
[[nodiscard]] PICO_API Result<> load_scene(World& world, const SceneBlueprint& blueprint,
                                           const SceneModels& models = {});
[[nodiscard]] PICO_API Result<Entity> load_prefab(World& world, const SceneBlueprint& blueprint,
                                                  const SceneModels& models = {});
[[nodiscard]] PICO_API Result<> restore_scene(World& world, const SceneDocument& captured,
                                              const ComponentRegistry& registry, const SceneModels& models = {});
[[nodiscard]] PICO_API Result<Entity> instantiate_prefab(World& world, const SceneDocument& document,
                                                         const ComponentRegistry& registry, Entity parent = {},
                                                         const SceneModels& models = {},
                                                         EntityIdentity identity = EntityIdentity::NEW);
[[nodiscard]] PICO_API Result<std::vector<Entity>> instantiate_linked_prefabs(World& world,
                                                                              std::span<const PrefabPlacement> prefabs,
                                                                              const ComponentRegistry& registry,
                                                                              const SceneModels& models = {});
}
