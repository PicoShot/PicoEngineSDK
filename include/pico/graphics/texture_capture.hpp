#pragma once

#include <pico/core/geometry.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace pico
{
struct TextureCaptureRequest
{
    std::string name;
    std::uint32_t mip = 0;
    std::uint32_t layer = 0;
};

struct CapturedTexture
{
    std::string name;
    Size size;
    std::string format;
    std::vector<std::uint8_t> bytes;
};

}
