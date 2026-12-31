#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>

namespace pico
{
class MaterialLibrary;
}

namespace pico::detail
{

struct PlantForm;

[[nodiscard]] Result<MaterialRef> create_blank_card_material(MaterialLibrary& materials);
[[nodiscard]] Result<MaterialRef> create_plant_card_material(MaterialLibrary& materials, const PlantForm& form);

}
