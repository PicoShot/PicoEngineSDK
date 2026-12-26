#pragma once

#include <cstdint>

namespace pico
{

enum class ActionType : std::uint8_t
{
    BUTTON,
    AXIS,
    VECTOR2,
};

}
