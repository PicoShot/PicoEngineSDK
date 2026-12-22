#pragma once
#include <pico/gui/gui.hpp>
#include <algorithm>
#include <cmath>
namespace pico::gui::detail
{
struct ButtonMetrics : ButtonDimensions
{
    float width(float content, float scale) const
    {
        return std::ceil(std::max(minimum_width * scale, content + 2.f * horizontal_padding * scale));
    }
};

inline ButtonMetrics button_metrics(ButtonSize size)
{
    const auto& metrics = active_theme().metrics;
    switch (size)
    {
    case ButtonSize::Small:
        return {metrics.small};
    case ButtonSize::Large:
        return {metrics.large};
    default:
        return {metrics.medium};
    }
}

}
