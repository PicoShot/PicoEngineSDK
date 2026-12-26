#pragma once

#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <map>

namespace pico::detail
{

class PlacedPrefabLinker
{
public:
    void link(const SceneBlueprint::Node& node, Entity entity);
    void link_restored(const SceneBlueprint::Node& node, Entity entity);

private:
    [[nodiscard]] Entity find_root(EntityId instance) const;

    std::map<EntityId, Entity> roots_;
};

}
