#pragma once

#include <string>
#include <string_view>

namespace pico::gui::detail
{

[[nodiscard]] std::string elide_start(std::string_view text, float width);

}
