#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct OutlineSettings
{
    bool enabled = false;
    Vec3 srgb_color{1.0f, 0.55f, 0.1f};
    float width_pixels = 2.0f;
    float occluded_opacity = 0.35f;

    bool operator==(const OutlineSettings&) const = default;
};

}
