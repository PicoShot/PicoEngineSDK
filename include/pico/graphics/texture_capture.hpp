#pragma once

#include <pico/core/geometry.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace pico
{
struct CapturedTexture
{
    std::string name;
    Size size;
    std::string format;
    std::vector<std::uint8_t> bytes;
};
}
