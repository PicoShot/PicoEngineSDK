#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct GroundGridSettings
{
    bool enabled = false;
    Vec3 srgb_line_color{0.85f, 0.85f, 0.85f};
    Vec3 srgb_x_axis_color{0.96f, 0.34f, 0.35f};
    Vec3 srgb_z_axis_color{0.28f, 0.64f, 1.0f};
    float smallest_cell_size = 1.0f;
    float line_width_pixels = 1.0f;
    float opacity = 0.45f;

    bool operator==(const GroundGridSettings&) const = default;
};

}
