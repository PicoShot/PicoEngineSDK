#pragma once

#include <pico/core/api.hpp>

#include <string>

namespace pico::gui
{

PICO_API bool copy_field(const char* label, const std::string& value);

}
