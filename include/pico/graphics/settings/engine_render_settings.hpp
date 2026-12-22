#pragma once

#include <pico/core/api.hpp>

namespace pico
{

class RenderSettingsRegistry;

PICO_API void register_engine_render_settings(RenderSettingsRegistry& registry);

}
