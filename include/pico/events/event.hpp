#pragma once

#include <pico/events/application_events.hpp>
#include <pico/input/input_events.hpp>
#include <pico/window/window_events.hpp>

#include <variant>

namespace pico
{

using Event =
    std::variant<QuitRequestedEvent, WindowCloseRequestedEvent, WindowResizedEvent, WindowPixelSizeChangedEvent,
                 WindowScaleChangedEvent, WindowDisplayChangedEvent, WindowModeChangedEvent, WindowFocusChangedEvent,
                 WindowMinimizedChangedEvent, DisplayAddedEvent, DisplayRemovedEvent, DisplayChangedEvent,
                 KeyPressedEvent, KeyReleasedEvent, TextInputEvent, MouseMovedEvent, MouseButtonPressedEvent,
                 MouseButtonReleasedEvent, MouseScrolledEvent, GamepadConnectedEvent, GamepadDisconnectedEvent,
                 GamepadButtonPressedEvent, GamepadButtonReleasedEvent, GamepadAxisMovedEvent>;

}
