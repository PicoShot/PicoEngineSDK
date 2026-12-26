#pragma once

#include <pico/math/types.hpp>

#include <cstdint>

namespace pico
{

enum class OutlineStyle : std::uint8_t
{
    NONE,
    PRIMARY,
    SECONDARY,
};

struct OutlineSettings
{
    bool enabled = false;
    Vec3 primary_srgb_color{1.0f, 0.55f, 0.1f};
    Vec3 secondary_srgb_color{0.3f, 0.62f, 1.0f};
    float width_pixels = 2.0f;
    float occluded_opacity = 0.35f;

    bool operator==(const OutlineSettings&) const = default;
};

}
