#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/prefab/prefab.hpp>

namespace pico
{

class ComponentRegistry;
struct SceneDocument;

[[nodiscard]] PICO_API Result<Prefab> compile_prefab(const SceneDocument& document, const ComponentRegistry& components,
                                                     PrefabSource& nested);

}
