#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace pico
{
enum class StringId : std::uint64_t
{
};

class Fnv1a64
{
public:
    constexpr void append(char byte) noexcept
    {
        value_ = (value_ ^ static_cast<unsigned char>(byte)) * 0x100000001b3ull;
    }

    constexpr void append(std::string_view text) noexcept
    {
        for (const char byte : text)
        {
            append(byte);
        }
    }

    [[nodiscard]] constexpr std::uint64_t value() const noexcept { return value_; }

private:
    std::uint64_t value_ = 0xcbf29ce484222325ull;
};

[[nodiscard]] constexpr StringId hash_id(std::string_view text) noexcept
{
    Fnv1a64 hash;
    hash.append(text);
    return static_cast<StringId>(hash.value());
}

consteval StringId operator""_id(const char* text, std::size_t length) noexcept
{
    return hash_id({text, length});
}
}
