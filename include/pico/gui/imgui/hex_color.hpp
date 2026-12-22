#pragma once
#include <pico/gui/core/types.hpp>

namespace pico::gui::detail
{
Interaction hex_field(const char* label, float* values, bool has_alpha);
}
