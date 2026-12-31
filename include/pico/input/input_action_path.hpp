#pragma once

#include <pico/core/hash.hpp>

#include <cstddef>
#include <string_view>

namespace pico
{

namespace detail
{

void action_path_needs_a_map_and_an_action();

[[nodiscard]] constexpr bool is_valid_action_path(std::string_view path) noexcept
{
    const auto slash = path.find('/');
    return slash != std::string_view::npos && slash > 0 && slash + 1 < path.size() &&
           !path.substr(slash + 1).contains('/');
}

}

class InputActionPath
{
public:
    template <std::size_t Size>
    consteval InputActionPath(const char (&text)[Size]) : InputActionPath(std::string_view(text, Size - 1))
    {
    }

    explicit consteval InputActionPath(std::string_view text) : text_(text), id_(hash_id(text))
    {
        if (!detail::is_valid_action_path(text))
        {
            detail::action_path_needs_a_map_and_an_action();
        }
    }

    [[nodiscard]] constexpr std::string_view text() const noexcept { return text_; }
    [[nodiscard]] constexpr StringId id() const noexcept { return id_; }
    [[nodiscard]] constexpr std::string_view map_name() const noexcept { return text_.substr(0, text_.find('/')); }
    [[nodiscard]] constexpr std::string_view action_name() const noexcept { return text_.substr(text_.find('/') + 1); }

private:
    std::string_view text_;
    StringId id_;
};

}
