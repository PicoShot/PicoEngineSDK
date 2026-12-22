#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct Size
{
    int width{};
    int height{};
    bool operator==(const Size&) const = default;
};

struct Rect
{
    int x{};
    int y{};
    Size size;
};

}
