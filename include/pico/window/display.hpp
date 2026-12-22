#pragma once

#include <pico/core/geometry.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace pico
{

enum class DisplayId : std::uint32_t
{
};

struct Display
{
    DisplayId id;
    std::string name;
    Rect bounds;
    Rect usable_bounds;
    float content_scale;
    bool primary;
};

struct DisplayMode
{
    Size pixels;
    double refresh_hz;
};

struct DisplayInfo
{
    DisplayMode desktop;
    DisplayMode current;
    std::vector<DisplayMode> supported_modes;
};

}
