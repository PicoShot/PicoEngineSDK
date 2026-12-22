#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace pico
{

enum class ErrorCode : std::uint8_t
{
    NOT_FOUND,
    ACCESS_DENIED,
    INVALID_ARGUMENT,
    INVALID_STATE,
    UNSUPPORTED,
    IO,
    PLATFORM,
};

[[nodiscard]] constexpr std::string_view to_string(ErrorCode code) noexcept
{
    constexpr std::string_view names[] = {
        "not_found", "access_denied", "invalid_argument", "invalid_state", "unsupported", "io", "platform"};
    return names[static_cast<std::size_t>(code)];
}

struct Error
{
    ErrorCode code;
    std::string message;
};

template <class... Args>
[[nodiscard]] std::unexpected<Error> make_error(ErrorCode code, std::format_string<Args...> format, Args&&... args)
{
    return std::unexpected(Error{code, std::format(format, std::forward<Args>(args)...)});
}

}

template <> struct std::formatter<::pico::Error> : std::formatter<std::string_view>
{
    auto format(const ::pico::Error& error, std::format_context& context) const
    {
        return std::formatter<std::string_view>::format(error.message, context);
    }
};
