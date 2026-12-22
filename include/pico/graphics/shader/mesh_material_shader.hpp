#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>

#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API Result<> validate_mesh_material_shader(const ShaderReflection& reflection, bool has_vertex_stage,
                                                              std::string_view shader);

}
