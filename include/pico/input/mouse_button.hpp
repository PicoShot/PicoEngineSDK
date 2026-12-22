#pragma once

#include <cstddef>
#include <cstdint>

namespace pico
{

enum class MouseButton : std::uint8_t
{
    LEFT = 1,
    MIDDLE,
    RIGHT,
    BACK,
    FORWARD,
};

inline constexpr std::size_t MOUSE_BUTTON_COUNT = 6;

}
