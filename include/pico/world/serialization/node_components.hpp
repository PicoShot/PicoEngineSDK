#pragma once

#include <pico/core/result.hpp>
#include <pico/serialization/json/json_reader.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <string_view>

namespace pico
{
class ComponentRegistry;
}

namespace pico::detail
{

[[nodiscard]] Result<> read_components(SceneBlueprint::Node& node, const JsonObject& components,
                                       const ComponentRegistry& registry);
void remove_component(SceneBlueprint::Node& node, std::string_view name, const ComponentRegistry& registry);

}
