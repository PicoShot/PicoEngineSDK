#pragma once

#include <pico/core/result.hpp>

namespace pico
{
class Material;
}

namespace pico::detail
{

[[nodiscard]] Result<> prepare_drawable_material(Material& material);

}
