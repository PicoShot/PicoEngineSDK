#pragma once

#include <cstdint>

namespace pico::detail
{

enum class DepthOutputs : std::uint8_t
{
    DEPTH,
    VELOCITY,
    GBUFFER,
    TRIANGLES,
};

}
