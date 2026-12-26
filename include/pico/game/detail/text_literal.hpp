#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace pico::detail
{

template <std::size_t Size> struct TextLiteral
{
    std::array<char, Size> characters{};

    consteval TextLiteral(const char (&text)[Size]) { std::ranges::copy(text, characters.begin()); }

    [[nodiscard]] constexpr std::string_view view() const noexcept { return {characters.data(), Size - 1}; }
};

}
