#pragma once

#include <pico/core/api.hpp>

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

enum class JsonLayout : std::uint8_t
{
    BLOCK,
    INLINE,
};

class PICO_API JsonWriter
{
public:
    void begin_object(JsonLayout layout = JsonLayout::BLOCK);
    void begin_object(std::string_view name, JsonLayout layout = JsonLayout::BLOCK);
    void end_object();
    void begin_array(JsonLayout layout = JsonLayout::BLOCK);
    void begin_array(std::string_view name, JsonLayout layout = JsonLayout::BLOCK);
    void end_array();

    void key(std::string_view name);
    void value(std::same_as<bool> auto flag) { write_value(flag ? "true" : "false"); }
    void value(std::integral auto number)
        requires(!std::same_as<decltype(number), bool>)
    {
        write_value(std::to_string(number));
    }
    void value(float number);
    void value(double number);
    void value(std::string_view text);
    void value(const char* text) { value(std::string_view(text)); }
    void value(const std::string& text) { value(std::string_view(text)); }
    void raw_value(std::string_view json) { write_value(json); }

    void field(std::string_view name, const auto& content)
    {
        key(name);
        value(content);
    }

    [[nodiscard]] std::string finish();

private:
    struct Scope
    {
        char close = '}';
        JsonLayout layout = JsonLayout::BLOCK;
        bool empty = true;
    };

    void begin(char open, char close, JsonLayout layout);
    void end(char close);
    void begin_item();
    void begin_line();
    void write_value(std::string_view json);
    void write_quoted(std::string_view text);

    std::string text_;
    std::vector<Scope> scopes_;
    std::size_t depth_ = 0;
    bool after_key_ = false;
};

}
