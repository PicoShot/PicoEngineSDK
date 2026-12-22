#pragma once

#include <pico/core/api.hpp>

namespace pico
{

class ComponentRegistry;

PICO_API void register_rendering_components(ComponentRegistry& registry);

}
