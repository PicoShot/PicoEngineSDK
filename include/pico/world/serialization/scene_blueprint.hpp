#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/reflection/reflected_value.hpp>
#include <pico/reflection/type_registry.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/world/components/core/missing_components.hpp>
#include <pico/world/detail/prefab_components.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/serialization/mesh_renderer_reference.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace pico
{

class ComponentRegistry;
class PrefabSource;
struct ComponentInfo;
struct SceneDocument;

struct SceneBlueprint
{
    struct Component
    {
        const ComponentInfo* info = nullptr;
        reflect::ReflectedValue value;
    };

    struct MeshPart
    {
        MeshRendererReference reference;
        bool enabled = true;
        RenderLayer layer{};
    };

    struct Link
    {
        const ComponentInfo* component = nullptr;
        std::size_t offset = 0;
        EntityId target;
    };

    struct PlacedPart
    {
        EntityId instance;
        EntityId source;
        AssetId prefab;
    };

    struct Node
    {
        EntityId id;
        std::uint64_t parent = 0;
        bool enabled = true;
        bool remembered = false;
        std::optional<MeshPart> mesh;
        std::vector<Component> components;
        std::vector<Link> links;
        MissingComponents missing;
        std::optional<PlacedPart> placed;
        std::optional<detail::MissingPrefab> missing_prefab;
        EntityId lost_parent;
    };

    AssetId id;
    bool prefab = false;
    std::vector<MeshRendererReference> mesh_renderers;
    std::vector<Node> nodes;
};

[[nodiscard]] PICO_API const void* find_component(const SceneBlueprint::Node& node, reflect::TypeId type) noexcept;

template <class Component> [[nodiscard]] const Component* find_component(const SceneBlueprint::Node& node) noexcept
{
    return static_cast<const Component*>(find_component(node, reflect::TypeRegistry::id_of<Component>()));
}

[[nodiscard]] PICO_API Result<SceneBlueprint> read_scene_blueprint(const SceneDocument& document,
                                                                   const ComponentRegistry& registry,
                                                                   PrefabSource* prefabs = nullptr);

}
