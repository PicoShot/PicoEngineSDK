#pragma once

#include <pico/core/api.hpp>

#include <string>
#include <string_view>

namespace pico::reflect
{

[[nodiscard]] PICO_API std::string make_display_name(std::string_view identifier);

}
