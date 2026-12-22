#pragma once
#include <pico/gui/theme.hpp>
#include <pico/core/hash.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace pico::gui
{
enum class Unit
{
    Fit,
    Pixels,
    Percent,
    Fraction
};
struct Length
{
    float value = 0;
    Unit unit = Unit::Fit;
    constexpr Length() = default;
    constexpr Length(float size, Unit mode = Unit::Pixels) : value(size), unit(mode) {}
    constexpr float resolve(float available, float scale, float fraction = 0) const
    {
        switch (unit)
        {
        case Unit::Pixels:
            return value * scale;
        case Unit::Percent:
            return available * value / 100;
        case Unit::Fraction:
            return value * fraction;
        default:
            return 0;
        }
    }
};
inline constexpr Length fit{};
inline constexpr Length fill{100, Unit::Percent};
namespace literals
{
consteval Length operator""_px(unsigned long long n)
{
    return {static_cast<float>(n)};
}
consteval Length operator""_pct(unsigned long long n)
{
    return {static_cast<float>(n), Unit::Percent};
}
consteval Length operator""_fr(unsigned long long n)
{
    return {static_cast<float>(n), Unit::Fraction};
}
}
struct Interaction
{
    bool triggered{}, hovered_state{}, active_state{}, double_click{}, context_click{}, activated{}, deactivated{},
        committed{};
    constexpr operator bool() const { return triggered; }
    bool changed() const { return triggered; }
    bool hovered() const { return hovered_state; }
    bool active() const { return active_state; }
    bool double_clicked() const { return double_click; }
    bool right_clicked() const { return context_click; }
    bool started() const { return activated; }
    bool finished() const { return deactivated; }
    bool edited_on_finish() const { return committed; }
};
enum class Variant
{
    Default,
    Primary,
    Danger,
    Quiet
};
enum class TextStyle
{
    Body,
    Heading,
    Muted,
    Accent,
    Wrapped
};
}
