#pragma once

#include <pico/core/api.hpp>
#include <pico/inspectors/material_property_target.hpp>

#include <string>
#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API std::string material_property_label(std::string_view name);
PICO_API void draw_material_render_state(MaterialPropertyTarget& target);
PICO_API void draw_material_properties(MaterialPropertyTarget& target);

}
