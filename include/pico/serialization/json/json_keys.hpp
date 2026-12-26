#pragma once

#include <pico/serialization/json/json_reader.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace pico
{

template <class Value> struct JsonKey
{
    Value value;
    std::string_view text;
};

template <class Value, std::size_t Count>
[[nodiscard]] constexpr std::string_view json_key(const std::array<JsonKey<Value>, Count>& keys, Value value) noexcept
{
    const auto found = std::ranges::find(keys, value, &JsonKey<Value>::value);
    return found == keys.end() ? keys.front().text : found->text;
}

template <class Value, std::size_t Count>
void read_json_key(const JsonValue& json, const std::array<JsonKey<Value>, Count>& keys, Value& value)
{
    std::string_view text;
    if (!json.read(text))
    {
        return;
    }
    if (const auto found = std::ranges::find(keys, text, &JsonKey<Value>::text); found != keys.end())
    {
        value = found->value;
    }
}

}
