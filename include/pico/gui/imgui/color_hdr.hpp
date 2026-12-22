#pragma once
#include <pico/gui/gui.hpp>
#include <algorithm>
#include <cmath>

namespace pico::gui::detail
{
inline bool draw_hdr_controls(float& exposure, float min_exposure, float max_exposure)
{
    if (min_exposure > max_exposure)
        std::swap(min_exposure, max_exposure);
    bool changed = false;

    if (slider("Exposure", exposure, {.min = min_exposure, .max = max_exposure, .format = "%+.2f EV", .clamp = true}))
        changed = true;

    const float min_intensity = std::exp2(min_exposure);
    const float max_intensity = std::exp2(max_exposure);
    float intensity = std::exp2(exposure);
    if (drag("Intensity", intensity,
             {.speed = std::max(0.01f, intensity * 0.02f),
              .min = min_intensity,
              .max = max_intensity,
              .format = "%.3f"}))
    {
        const float clamped = std::clamp(intensity, min_intensity, max_intensity);
        exposure = std::clamp(std::log2(std::max(clamped, 1e-6f)), min_exposure, max_exposure);
        changed = true;
    }

    return changed;
}
}
