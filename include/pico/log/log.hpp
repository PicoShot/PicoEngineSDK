#pragma once

#include <pico/core/api.hpp>
#include <pico/log/log_level.hpp>
#include <pico/log/log_sink.hpp>

#include <format>
#include <iterator>
#include <memory>
#include <source_location>
#include <string>
#include <string_view>

#define PICO_LOG(level, ...) ::pico::log::write_formatted(level, std::source_location::current(), __VA_ARGS__)
#define PICO_LOG_TRACE(...) PICO_LOG(::pico::LogLevel::TRACE, __VA_ARGS__)
#define PICO_LOG_DEBUG(...) PICO_LOG(::pico::LogLevel::DEBUG, __VA_ARGS__)
#define PICO_LOG_INFO(...) PICO_LOG(::pico::LogLevel::INFO, __VA_ARGS__)
#define PICO_LOG_WARN(...) PICO_LOG(::pico::LogLevel::WARN, __VA_ARGS__)
#define PICO_LOG_ERROR(...) PICO_LOG(::pico::LogLevel::ERR, __VA_ARGS__)
#define PICO_LOG_CRITICAL(...) PICO_LOG(::pico::LogLevel::CRITICAL, __VA_ARGS__)

namespace pico::log
{

PICO_API void set_level(LogLevel level) noexcept;
[[nodiscard]] PICO_API LogLevel level() noexcept;
[[nodiscard]] PICO_API bool is_enabled(LogLevel level) noexcept;

PICO_API void add_sink(std::shared_ptr<LogSink> sink);
PICO_API void remove_sink(const LogSink& sink);

PICO_API void write(LogLevel level, std::string_view text,
                    std::source_location location = std::source_location::current());

namespace detail
{
[[nodiscard]] PICO_API std::string& format_buffer() noexcept;
}

template <class... Args>
void write_formatted(LogLevel level, std::source_location location, std::format_string<Args...> format, Args&&... args)
{
    if (!is_enabled(level))
    {
        return;
    }
    auto& buffer = detail::format_buffer();
    buffer.clear();
    std::vformat_to(std::back_inserter(buffer), format.get(), std::make_format_args(args...));
    write(level, buffer, location);
}

}
