#pragma once

#include <pico/core/api.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/prefab/prefab.hpp>

#include <map>
#include <vector>

namespace pico
{

struct PlacedCopy
{
    struct AddedEntity
    {
        Entity entity;
        EntityId under;
    };

    Entity root;
    std::map<EntityId, Entity> members;
    std::vector<AddedEntity> added;

    [[nodiscard]] PICO_API static PlacedCopy find(Entity root, const Prefab& prefab);
    [[nodiscard]] PICO_API std::vector<EntityId> find_removed(const Prefab& prefab) const;
};

}
