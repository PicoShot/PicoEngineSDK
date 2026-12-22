#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace pico
{

enum class BuiltinTexture : std::uint8_t
{
    WHITE,
    BLACK,
    FLAT_NORMAL,
};

inline constexpr std::uint32_t BUILTIN_TEXTURE_COUNT = 3;
inline constexpr std::string_view BUILTIN_TEXTURE_SCHEME = "builtin://";

[[nodiscard]] constexpr std::string_view to_string(BuiltinTexture texture) noexcept
{
    constexpr std::string_view names[] = {"white", "black", "flat_normal"};
    return names[static_cast<std::size_t>(texture)];
}

[[nodiscard]] constexpr std::optional<BuiltinTexture> builtin_texture_from_name(std::string_view name) noexcept
{
    for (std::uint32_t i = 0; i < BUILTIN_TEXTURE_COUNT; ++i)
    {
        if (to_string(static_cast<BuiltinTexture>(i)) == name)
        {
            return static_cast<BuiltinTexture>(i);
        }
    }
    return std::nullopt;
}

}
