#pragma once

#include <cstdint>

namespace pico
{

enum class CursorMode : std::uint8_t
{
    NORMAL,
    HIDDEN,
    LOCKED,
};

}
