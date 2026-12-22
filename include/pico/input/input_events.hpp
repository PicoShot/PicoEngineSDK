#pragma once

#include <pico/core/geometry.hpp>
#include <pico/input/gamepad_types.hpp>
#include <pico/input/key.hpp>
#include <pico/input/mouse_button.hpp>
#include <pico/window/window_types.hpp>

#include <cstdint>
#include <string>

namespace pico
{

struct KeyPressedEvent
{
    WindowId window;
    Key key;
    bool repeat;
};

struct KeyReleasedEvent
{
    WindowId window;
    Key key;
};

struct TextInputEvent
{
    WindowId window;
    std::string text;
};

struct MouseMovedEvent
{
    WindowId window;
    Vec2 position;
    Vec2 delta;
};

struct MouseButtonPressedEvent
{
    WindowId window;
    MouseButton button;
    Vec2 position;
    std::uint8_t clicks;
};

struct MouseButtonReleasedEvent
{
    WindowId window;
    MouseButton button;
    Vec2 position;
};

struct MouseScrolledEvent
{
    WindowId window;
    Vec2 delta;
};

struct GamepadConnectedEvent
{
    GamepadId gamepad;
};

struct GamepadDisconnectedEvent
{
    GamepadId gamepad;
};

struct GamepadButtonPressedEvent
{
    GamepadId gamepad;
    GamepadButton button;
};

struct GamepadButtonReleasedEvent
{
    GamepadId gamepad;
    GamepadButton button;
};

struct GamepadAxisMovedEvent
{
    GamepadId gamepad;
    GamepadAxis axis;
    float value;
};

}
