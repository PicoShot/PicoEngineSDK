#pragma once

#include <pico/graphics/shadows/shadow_casters.hpp>
#include <pico/graphics/vegetation/detail/shown_plant_form.hpp>
#include <pico/graphics/vegetation/detail/plant_parts.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

[[nodiscard]] bool casts_swaying_shadow(const ShownPlantForm& shown, const PlantParts& parts) noexcept;
[[nodiscard]] ShadowCasterChange swaying_shadows_around(const Vec3& viewer, RenderLayerMask layers) noexcept;

}
