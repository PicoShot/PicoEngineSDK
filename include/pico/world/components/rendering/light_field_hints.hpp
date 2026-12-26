#pragma once

#include <array>
#include <string_view>

#include <pico/reflection/field_hints.hpp>

namespace pico::light_field_hints
{

inline constexpr std::array<std::string_view, 1> REMOVED_FIELDS = {"shadow_bias"};

inline constexpr reflect::FieldHints COLOR{.color = true};

inline constexpr reflect::FieldHints RANGE{.display_range = {0.1f, 200.0f}, .display_step = 0.25f};

inline constexpr reflect::FieldHints LOCAL_INTENSITY{.display_range = {0.0f, 500.0f}, .display_step = 0.5f};

inline constexpr reflect::FieldHints SHADOW_DEPTH_BIAS{.display_name = "Depth Bias",
                                                       .display_range = {0.0f, 10.0f},
                                                       .display_step = 0.1f,
                                                       .display_format = "%.1f texels",
                                                       .shown_when = reflect::when("cast_shadows")};

inline constexpr reflect::FieldHints SHADOW_NORMAL_BIAS{.display_name = "Normal Bias",
                                                        .display_range = {0.0f, 5.0f},
                                                        .display_step = 0.05f,
                                                        .display_format = "%.2f texels",
                                                        .shown_when = reflect::when("cast_shadows")};

}
