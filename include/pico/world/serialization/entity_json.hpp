#pragma once

#include <pico/core/result.hpp>
#include <pico/serialization/json/json_writer.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/serialization/mesh_renderer_json.hpp>
#include <pico/world/serialization/scene_models.hpp>

#include <span>
#include <string_view>

namespace pico::detail
{

[[nodiscard]] Result<MeshRendererRecord> read_mesh_part(Entity entity, const SceneModels& models);
[[nodiscard]] Result<> write_component(JsonWriter& json, const ComponentInfo& component, Entity entity,
                                       const SceneModels& models);
[[nodiscard]] Result<> write_component_entries(JsonWriter& json, Entity entity, const ComponentRegistry& registry,
                                               const SceneModels& models, std::span<const reflect::TypeId> except = {});
[[nodiscard]] Result<> write_components(JsonWriter& json, std::string_view name, Entity entity,
                                        const ComponentRegistry& registry, const SceneModels& models);

}
