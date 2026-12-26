#pragma once

#include <pico/reflection/field_hints.hpp>

namespace pico::sky_image_hints
{

inline constexpr reflect::FieldHints ROTATION{
    .display_name = "Rotation", .display_range = {-180.0f, 180.0f}, .display_format = "%.0f deg"};

inline constexpr reflect::FieldHints EXPOSURE{.display_range = {-8.0f, 8.0f},
                                              .display_format = "%+.2f EV",
                                              .tooltip = "Each step up doubles the light of the sky"};

inline constexpr reflect::FieldHints TINT{.color = true};

}
