#pragma once

#include <pico/core/result.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <vector>

namespace pico
{
class ComponentRegistry;
class PrefabSource;
struct SceneDocument;
}

namespace pico::detail
{

[[nodiscard]] Result<> read_scene_contents(SceneDocument& document);
[[nodiscard]] Result<std::vector<SceneBlueprint::Node>> read_scene_nodes(const SceneDocument& document,
                                                                         const ComponentRegistry& registry,
                                                                         PrefabSource* prefabs);
void number_missing_ids(std::vector<SceneBlueprint::Node>& nodes);

}
