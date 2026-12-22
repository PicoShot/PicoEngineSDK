#pragma once

#include <pico/core/error.hpp>
#include <pico/core/macros.hpp>

#include <expected>
#include <utility>

namespace pico
{

template <class T = void> using Result = std::expected<T, Error>;

}

#define PICO_TRY(expression)                                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        auto&& pico_try_result_ = (expression);                                                                        \
        if (!pico_try_result_) [[unlikely]]                                                                            \
        {                                                                                                              \
            return std::unexpected(std::forward<decltype(pico_try_result_)>(pico_try_result_).error());                \
        }                                                                                                              \
    } while (false)

#define PICO_TRY_ASSIGN(declaration, expression)                                                                       \
    PICO_DETAIL_TRY_ASSIGN(declaration, expression, PICO_CONCAT(pico_try_result_, __LINE__))

#define PICO_DETAIL_TRY_ASSIGN(declaration, expression, result)                                                        \
    auto&& result = (expression);                                                                                      \
    if (!result) [[unlikely]]                                                                                          \
    {                                                                                                                  \
        return std::unexpected(std::forward<decltype(result)>(result).error());                                        \
    }                                                                                                                  \
    declaration = *std::forward<decltype(result)>(result)
