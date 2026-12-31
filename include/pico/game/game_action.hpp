#pragma once

#include <pico/game/detail/declaration.hpp>
#include <pico/game/detail/text_literal.hpp>
#include <pico/input/input_action_path.hpp>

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

template <TextLiteral Path, TextLiteral File, int Line> struct ActionUse
{
    static_assert(is_valid_action_path(Path.view()),
                  "PICO_ACTION needs the map and the action, such as \"Driving/Throttle\"");

    static constexpr auto TEXT = Path;
    static constexpr InputActionPath PATH{TEXT.view()};
    static inline const Declaration<DeclaredAction> declaration{
        {.path = TEXT.view(), .file = File.view(), .line = Line}};
};

template <TextLiteral Path, TextLiteral File, int Line> [[nodiscard]] InputActionPath use_action() noexcept
{
    using Use = ActionUse<Path, File, Line>;
    static_cast<void>(&Use::declaration);
    return Use::PATH;
}

}

}

#define PICO_ACTION(path) (::pico::detail::use_action<path, __FILE_NAME__, __LINE__>())
