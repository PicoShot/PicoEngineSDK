#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace pico
{

enum class LogLevel : std::uint8_t
{
    TRACE,
    DEBUG,
    INFO,
    WARN,
    ERR,
    CRITICAL,
    OFF,
};

[[nodiscard]] constexpr std::string_view to_string(LogLevel level) noexcept
{
    constexpr std::string_view names[] = {"trace", "debug", "info", "warn", "error", "critical", "off"};
    return names[static_cast<std::size_t>(level)];
}

}
