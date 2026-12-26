#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/serialization/scene.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <span>

namespace pico
{

[[nodiscard]] PICO_API Result<> update_copy(Entity root, const SceneBlueprint& blueprint,
                                            const ComponentRegistry& registry, const SceneModels& models);
[[nodiscard]] PICO_API Result<> restore_in_place(World& world, std::span<const SceneDocument> captured,
                                                 const ComponentRegistry& registry, const SceneModels& models);

}
