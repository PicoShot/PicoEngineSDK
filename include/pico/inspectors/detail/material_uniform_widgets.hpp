#pragma once

#include <pico/inspectors/material_property_target.hpp>

#include <string>
#include <string_view>

namespace pico::detail
{

[[nodiscard]] std::string material_widget_label(std::string_view name, const ShaderPropertyPresentation& presentation,
                                                bool overridden);
void draw_material_uniform(MaterialPropertyTarget& target, const ShaderUniform& uniform, const std::string& label);

}
