#pragma once

#include <pico/core/api.hpp>
#include <pico/input/input_control.hpp>

#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API std::string_view control_display_name(InputControl control, GamepadLayout layout) noexcept;

}
