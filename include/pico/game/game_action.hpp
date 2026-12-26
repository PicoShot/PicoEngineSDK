#pragma once

#include <pico/game/detail/declaration.hpp>
#include <pico/game/detail/text_literal.hpp>

#include <string_view>

namespace pico
{

struct DeclaredAction
{
    std::string_view path;
    std::string_view file;
    int line = 0;
};

namespace detail
{

[[nodiscard]] constexpr bool is_valid_action_path(std::string_view path) noexcept
{
    const auto slash = path.find('/');
    return slash != std::string_view::npos && slash > 0 && slash + 1 < path.size() &&
           !path.substr(slash + 1).contains('/');
}

template <TextLiteral Path, TextLiteral File, int Line> struct ActionUse
{
    static_assert(is_valid_action_path(Path.view()),
                  "PICO_ACTION needs the map and the action, such as \"Driving/Throttle\"");

    static constexpr auto PATH = Path;
    static inline const Declaration<DeclaredAction> declaration{
        {.path = PATH.view(), .file = File.view(), .line = Line}};
};

template <TextLiteral Path, TextLiteral File, int Line> [[nodiscard]] std::string_view use_action() noexcept
{
    using Use = ActionUse<Path, File, Line>;
    static_cast<void>(&Use::declaration);
    return Use::PATH.view();
}

}

}

#define PICO_ACTION(path) (::pico::detail::use_action<path, __FILE_NAME__, __LINE__>())
