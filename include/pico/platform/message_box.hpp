#pragma once

#include <pico/core/api.hpp>

#include <string_view>

namespace pico
{

PICO_API void show_error_message(std::string_view title, std::string_view message);

}
