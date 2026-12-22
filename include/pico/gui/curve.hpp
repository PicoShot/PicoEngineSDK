#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <cstddef>
#include <string_view>
#include <vector>

namespace pico::gui
{
enum class TangentMode
{
    Auto,
    Linear,
    Aligned,
    Free,
    Step
};

struct Keyframe
{
    float time = 0.f;
    float value = 0.f;
    float in_tangent = 0.f;
    float out_tangent = 0.f;
    TangentMode mode = TangentMode::Auto;
};

struct Curve
{
    std::vector<Keyframe> keys{{0.f, 0.f}, {1.f, 1.f}};

    [[nodiscard]] PICO_API float evaluate(float time) const noexcept;
};

struct CurveOptions
{
    glm::vec2 time_range{0.f, 1.f};
    glm::vec2 value_range{0.f, 1.f};
    std::size_t max_keys = 32;
};

[[nodiscard]] PICO_API std::string_view to_string(TangentMode mode) noexcept;

PICO_API Interaction curve_editor(const char* label, Curve& curve, CurveOptions options = {});
}
