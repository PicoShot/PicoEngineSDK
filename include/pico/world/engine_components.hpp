#pragma once

#include <pico/core/api.hpp>
#include <pico/world/component_registry.hpp>

namespace pico
{

PICO_API void register_engine_components(ComponentRegistry& registry);

}
