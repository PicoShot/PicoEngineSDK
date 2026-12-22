#pragma once

#include <pico/core/api.hpp>
#include <pico/core/debug_break.hpp>

#include <format>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace pico::detail
{

enum class AssertAction
{
    CONTINUE,
    RETRY,
    BREAK,
};

struct AssertSite
{
    void* state = nullptr;
};

[[nodiscard]] PICO_API AssertAction report_assert(AssertSite& site, const char* condition, std::string_view message,
                                                  std::source_location location);
[[noreturn]] PICO_API void panic(std::string_view message, std::source_location location);

[[nodiscard]] inline std::string assert_message()
{
    return {};
}

template <class... Args> [[nodiscard]] std::string assert_message(std::format_string<Args...> format, Args&&... args)
{
    return std::format(format, std::forward<Args>(args)...);
}

}

#define PICO_PANIC(...)                                                                                                \
    ::pico::detail::panic(::pico::detail::assert_message(__VA_ARGS__), std::source_location::current())

#if defined(PICO_ENABLE_ASSERTS)
#define PICO_ASSERT(condition, ...)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        static ::pico::detail::AssertSite pico_assert_site_;                                                           \
        while (!(condition)) [[unlikely]]                                                                              \
        {                                                                                                              \
            const auto pico_assert_action_ = ::pico::detail::report_assert(                                            \
                pico_assert_site_, #condition, ::pico::detail::assert_message(__VA_ARGS__),                            \
                std::source_location::current());                                                                      \
            if (pico_assert_action_ == ::pico::detail::AssertAction::BREAK)                                            \
            {                                                                                                          \
                PICO_DEBUG_BREAK();                                                                                    \
            }                                                                                                          \
            if (pico_assert_action_ != ::pico::detail::AssertAction::RETRY)                                            \
            {                                                                                                          \
                break;                                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    } while (false)
#define PICO_VERIFY(condition, ...) PICO_ASSERT(condition __VA_OPT__(, ) __VA_ARGS__)
#define PICO_UNREACHABLE() PICO_PANIC("Reached code marked unreachable")
#else
#define PICO_ASSERT(condition, ...)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        (void)sizeof(condition);                                                                                       \
    } while (false)
#define PICO_VERIFY(condition, ...)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        (void)(condition);                                                                                             \
    } while (false)
#define PICO_UNREACHABLE() std::unreachable()
#endif
