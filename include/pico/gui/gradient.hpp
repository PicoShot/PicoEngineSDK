#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <cstddef>
#include <string_view>
#include <vector>

namespace pico::gui
{
enum class GradientMode
{
    Blend,
    Smooth,
    Fixed
};

struct ColorStop
{
    float position = 0.f;
    glm::vec3 color{1.f};
};

struct AlphaStop
{
    float position = 0.f;
    float alpha = 1.f;
};

struct Gradient
{
    std::vector<ColorStop> color_stops{{0.f, {0.f, 0.f, 0.f}}, {1.f, {1.f, 1.f, 1.f}}};
    std::vector<AlphaStop> alpha_stops{{0.f, 1.f}, {1.f, 1.f}};
    GradientMode mode = GradientMode::Blend;

    [[nodiscard]] PICO_API glm::vec4 evaluate(float t) const noexcept;
};

struct GradientOptions
{
    bool hdr = false;
    std::size_t max_stops = 16;
};

[[nodiscard]] PICO_API std::string_view to_string(GradientMode mode) noexcept;

PICO_API Interaction gradient_editor(const char* label, Gradient& gradient, GradientOptions options = {});
}
