#pragma once

#include <pico/core/api.hpp>
#include <pico/input/gamepad_types.hpp>
#include <pico/input/key.hpp>
#include <pico/input/mouse_button.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace pico
{

enum class InputDevice : std::uint8_t
{
    NONE,
    KEYBOARD,
    MOUSE,
    GAMEPAD,
};

enum class ControlKind : std::uint8_t
{
    BUTTON,
    AXIS,
    VECTOR2,
};

enum class InputScheme : std::uint8_t
{
    KEYBOARD_MOUSE,
    GAMEPAD,
};

enum class MouseControl : std::uint16_t
{
    LEFT_BUTTON = 1,
    MIDDLE_BUTTON,
    RIGHT_BUTTON,
    BACK_BUTTON,
    FORWARD_BUTTON,
    POSITION = 16,
    DELTA,
    DELTA_X,
    DELTA_Y,
    SCROLL,
    SCROLL_X,
    SCROLL_Y,
    SCROLL_UP,
    SCROLL_DOWN,
};

enum class GamepadControl : std::uint16_t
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

    LEFT_TRIGGER = 64,
    RIGHT_TRIGGER,
    LEFT_STICK,
    RIGHT_STICK,
    DPAD,
    LEFT_STICK_X,
    LEFT_STICK_Y,
    RIGHT_STICK_X,
    RIGHT_STICK_Y,
    LEFT_STICK_UP,
    LEFT_STICK_DOWN,
    LEFT_STICK_LEFT,
    LEFT_STICK_RIGHT,
    RIGHT_STICK_UP,
    RIGHT_STICK_DOWN,
    RIGHT_STICK_LEFT,
    RIGHT_STICK_RIGHT,
};

struct InputControl
{
    InputDevice device = InputDevice::NONE;
    std::uint16_t id = 0;

    constexpr InputControl() = default;
    constexpr InputControl(InputDevice device_type, std::uint16_t control_id) : device(device_type), id(control_id) {}
    constexpr InputControl(Key key) : device(InputDevice::KEYBOARD), id(static_cast<std::uint16_t>(key)) {}
    constexpr InputControl(MouseButton button) : device(InputDevice::MOUSE), id(static_cast<std::uint16_t>(button)) {}
    constexpr InputControl(MouseControl control) : device(InputDevice::MOUSE), id(static_cast<std::uint16_t>(control))
    {
    }
    constexpr InputControl(GamepadButton button) : device(InputDevice::GAMEPAD), id(static_cast<std::uint16_t>(button))
    {
    }
    constexpr InputControl(GamepadControl control)
        : device(InputDevice::GAMEPAD), id(static_cast<std::uint16_t>(control))
    {
    }

    [[nodiscard]] constexpr bool valid() const noexcept { return device != InputDevice::NONE; }
    [[nodiscard]] constexpr ControlKind kind() const noexcept;
    [[nodiscard]] constexpr InputScheme scheme() const noexcept
    {
        return device == InputDevice::GAMEPAD ? InputScheme::GAMEPAD : InputScheme::KEYBOARD_MOUSE;
    }

    constexpr bool operator==(const InputControl&) const = default;
};

constexpr ControlKind InputControl::kind() const noexcept
{
    if (device == InputDevice::MOUSE)
    {
        switch (static_cast<MouseControl>(id))
        {
        case MouseControl::POSITION:
        case MouseControl::DELTA:
        case MouseControl::SCROLL:
            return ControlKind::VECTOR2;
        case MouseControl::DELTA_X:
        case MouseControl::DELTA_Y:
        case MouseControl::SCROLL_X:
        case MouseControl::SCROLL_Y:
            return ControlKind::AXIS;
        default:
            return ControlKind::BUTTON;
        }
    }
    if (device == InputDevice::GAMEPAD)
    {
        switch (static_cast<GamepadControl>(id))
        {
        case GamepadControl::LEFT_STICK:
        case GamepadControl::RIGHT_STICK:
        case GamepadControl::DPAD:
            return ControlKind::VECTOR2;
        case GamepadControl::LEFT_STICK_X:
        case GamepadControl::LEFT_STICK_Y:
        case GamepadControl::RIGHT_STICK_X:
        case GamepadControl::RIGHT_STICK_Y:
            return ControlKind::AXIS;
        default:
            return ControlKind::BUTTON;
        }
    }
    return ControlKind::BUTTON;
}

[[nodiscard]] PICO_API float actuation(Vec2 value, ControlKind kind) noexcept;

[[nodiscard]] PICO_API std::string_view control_path(InputControl control) noexcept;
[[nodiscard]] PICO_API std::optional<InputControl> parse_control(std::string_view path) noexcept;
[[nodiscard]] PICO_API std::span<const InputControl> device_controls(InputDevice device) noexcept;
[[nodiscard]] PICO_API bool control_depends_on(InputControl control, InputControl source) noexcept;

}
