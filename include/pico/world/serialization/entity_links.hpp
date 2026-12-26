#pragma once

#include <pico/core/api.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <cstddef>
#include <span>
#include <string>
#include <vector>

namespace pico
{
struct BrokenEntityLink;
class ComponentRegistry;
class World;

PICO_API void clear_missing_links(World& world, const ComponentRegistry& registry);
}

namespace pico::detail
{

class EntityLinker
{
public:
    void reserve(std::size_t entities) { spawned_.reserve(entities); }
    void add(const SceneBlueprint::Node& node, Entity entity);
    void connect(World& world) const;

private:
    struct SpawnedEntity
    {
        EntityId id;
        Entity entity;
    };

    struct PendingLink
    {
        Entity owner;
        SceneBlueprint::Link link;
    };

    std::vector<SpawnedEntity> spawned_;
    std::vector<PendingLink> pending_;
};

[[nodiscard]] bool has_entity_fields(const reflect::TypeInfo& type);
void find_broken_links(std::size_t node, const reflect::TypeInfo& type, const void* value,
                       std::vector<BrokenEntityLink>& broken);
void restore_broken_links(const SceneBlueprint& blueprint, std::span<const BrokenEntityLink> broken,
                          std::span<const Entity> spawned);

}
