#pragma once

#include <pico/core/result.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/serialization/scene.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <span>
#include <vector>

namespace pico
{
class ComponentRegistry;
class SceneModels;
class World;
}

namespace pico::detail
{

struct EntityUpdate
{
    std::span<const entt::entity> handles;
    std::span<const BrokenEntityLink> broken_links;
};

[[nodiscard]] Result<std::vector<Entity>> update_entities(World& world, const SceneBlueprint& blueprint,
                                                          const ComponentRegistry& registry, const SceneModels& models,
                                                          const EntityUpdate& update);

}
