#pragma once

#include <pico/core/geometry.hpp>
#include <pico/window/display.hpp>
#include <pico/window/window_types.hpp>

namespace pico
{

struct WindowCloseRequestedEvent
{
    WindowId window;
};

struct WindowResizedEvent
{
    WindowId window;
    Size logical_size;
};

struct WindowPixelSizeChangedEvent
{
    WindowId window;
    Size pixel_size;
};

struct WindowScaleChangedEvent
{
    WindowId window;
    float display_scale;
};

struct WindowDisplayChangedEvent
{
    WindowId window;
    DisplayId display;
};

struct WindowModeChangedEvent
{
    WindowId window;
    WindowMode mode;
};

struct WindowFocusChangedEvent
{
    WindowId window;
    bool focused;
};

struct WindowMinimizedChangedEvent
{
    WindowId window;
    bool minimized;
};

struct DisplayAddedEvent
{
    DisplayId display;
};

struct DisplayRemovedEvent
{
    DisplayId display;
};

struct DisplayChangedEvent
{
    DisplayId display;
};

}
