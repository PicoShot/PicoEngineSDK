#pragma once

#include <pico/core/api.hpp>
#include <pico/world/scene_id.hpp>

namespace pico
{

class World;

PICO_API void report_missing_components(World& world, SceneId scene);

}
