#pragma once

#include <pico/core/geometry.hpp>
#include <pico/window/display.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace pico
{

enum class WindowId : std::uint32_t
{
};

enum class WindowMode
{
    WINDOWED,
    BORDERLESS,
};

struct WindowDesc
{
    std::string title = "PicoEngine";
    Size size{1280, 720};
    bool resizable = true;
    bool visible = true;
    WindowMode mode = WindowMode::WINDOWED;
    std::optional<DisplayId> display;
};

struct WindowMetrics
{
    Size logical_size;
    Size pixel_size;
    float display_scale{};
    DisplayId display{};
    double refresh_hz{};
    WindowMode mode = WindowMode::WINDOWED;
};

}
