#pragma once

#include <cstddef>
#include <cstdint>

namespace pico
{

enum class GamepadId : std::uint32_t
{
};

enum class GamepadButton : std::uint8_t
{
    SOUTH,
    EAST,
    WEST,
    NORTH,
    SELECT,
    GUIDE,
    START,
    LEFT_STICK_PRESS,
    RIGHT_STICK_PRESS,
    LEFT_SHOULDER,
    RIGHT_SHOULDER,
    DPAD_UP,
    DPAD_DOWN,
    DPAD_LEFT,
    DPAD_RIGHT,
    MISC_1,
    RIGHT_PADDLE_1,
    LEFT_PADDLE_1,
    RIGHT_PADDLE_2,
    LEFT_PADDLE_2,
    TOUCHPAD,
    MISC_2,
    MISC_3,
    MISC_4,
    MISC_5,
    MISC_6,
};

inline constexpr std::size_t GAMEPAD_BUTTON_COUNT = 26;

enum class GamepadAxis : std::uint8_t
{
    LEFT_X,
    LEFT_Y,
    RIGHT_X,
    RIGHT_Y,
    LEFT_TRIGGER,
    RIGHT_TRIGGER,
};

inline constexpr std::size_t GAMEPAD_AXIS_COUNT = 6;

enum class GamepadLayout : std::uint8_t
{
    XBOX,
    PLAYSTATION,
    NINTENDO,
};

}
