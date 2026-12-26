#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/input/input_actions_document.hpp>

#include <string>
#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API Result<InputActionsDocument> parse_input_actions(std::string_view text);
[[nodiscard]] PICO_API std::string serialize_input_actions(const InputActionsDocument& document);

}
