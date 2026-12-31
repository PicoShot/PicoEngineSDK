#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct ColorGradingSettings
{
    float temperature = 0.0f;
    float tint = 0.0f;
    float contrast = 1.0f;
    float saturation = 1.0f;
    Vec3 shadow_color{1.0f};
    Vec3 highlight_color{1.0f};

    [[nodiscard]] bool is_neutral() const noexcept { return *this == ColorGradingSettings{}; }

    bool operator==(const ColorGradingSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<ColorGradingSettings>)
{
    using Grading = ColorGradingSettings;
    return reflect::type<Grading>(
        "ColorGradingSettings", {.display_name = "Color Grading", .category = render_settings_categories::IMAGE},
        reflect::field<&Grading::temperature>(
            "temperature",
            {.display_range = {-1.0f, 1.0f}, .tooltip = "Below 0 makes the picture bluer, above 0 warmer"}),
        reflect::field<&Grading::tint>(
            "tint", {.display_range = {-1.0f, 1.0f}, .tooltip = "Below 0 makes the picture greener, above 0 pinker"}),
        reflect::field<&Grading::contrast>("contrast", {.display_range = {0.5f, 2.0f}}),
        reflect::field<&Grading::saturation>("saturation", {.display_range = {0.0f, 2.0f}}),
        reflect::field<&Grading::shadow_color>(
            "shadow_color", {.color = true, .tooltip = "Tints dark places without making them darker"}),
        reflect::field<&Grading::highlight_color>(
            "highlight_color", {.color = true, .tooltip = "Tints bright places without making them darker"}));
}

}
