#pragma once

#include <pico/core/api.hpp>

namespace pico
{

class ComponentRegistry;

PICO_API void register_physics_components(ComponentRegistry& registry);

}
