#pragma once

#include <pico/assets/source_extensions.hpp>
#include <pico/game/detail/text_literal.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace pico::detail
{

inline constexpr std::string_view PATH_SCHEME_SEPARATOR = "://";
inline constexpr std::string_view GAME_ASSET_SCHEME = "project://";
inline constexpr std::size_t LONGEST_COOKED_EXTENSION = 8;

template <std::size_t Capacity> struct PathBuffer
{
    std::array<char, Capacity> characters{};
    std::size_t length = 0;

    constexpr void append(std::string_view text)
    {
        std::ranges::copy(text, characters.begin() + static_cast<std::ptrdiff_t>(length));
        length += text.size();
    }

    [[nodiscard]] constexpr std::string_view view() const noexcept { return {characters.data(), length}; }
};

[[nodiscard]] constexpr bool is_valid_asset_path(std::string_view path) noexcept
{
    return !path.empty() && !path.starts_with('/') && !path.ends_with('/') && !path.contains('\\') &&
           !path.contains("..") && (!path.contains(PATH_SCHEME_SEPARATOR) || path.starts_with(GAME_ASSET_SCHEME));
}

template <TextLiteral Written> [[nodiscard]] consteval auto catalog_path()
{
    constexpr auto written = Written.view();
    constexpr auto name_begin = written.rfind('/') + 1;
    constexpr auto dot = written.rfind('.');
    constexpr bool has_extension = dot != std::string_view::npos && dot >= name_begin;
    PathBuffer<GAME_ASSET_SCHEME.size() + written.size() + LONGEST_COOKED_EXTENSION> path;
    if (!written.starts_with(GAME_ASSET_SCHEME))
    {
        path.append(GAME_ASSET_SCHEME);
    }
    path.append(has_extension ? written.substr(0, dot) : written);
    if (has_extension)
    {
        path.append(cooked_extension_of(written.substr(dot)));
    }
    return path;
}

}
