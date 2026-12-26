#pragma once

#include <pico/core/api.hpp>
#include <pico/serialization/json/json_reader.hpp>

#include <optional>
#include <string>

namespace pico
{

[[nodiscard]] PICO_API std::string merge_json(const JsonValue& base, const JsonValue& changes);
[[nodiscard]] PICO_API std::optional<std::string> find_json_changes(const JsonValue& base, const JsonValue& changed);

}
