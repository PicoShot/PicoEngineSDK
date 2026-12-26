#pragma once

#include <pico/graphics/material/material.hpp>

namespace pico::detail
{

struct ShaderProgram;

[[nodiscard]] AlphaMode drawn_alpha_mode(const ShaderProgram& program, AlphaMode chosen) noexcept;
[[nodiscard]] AlphaMode drawn_alpha_mode(const Material& material) noexcept;

}
