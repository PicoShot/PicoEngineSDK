#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/shortcut.hpp>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico::gui
{
struct Command
{
    std::string_view label;
    std::string_view category{};
    const char* icon = nullptr;
    std::string_view keywords{};
};

struct CommandPalette
{
    struct Match
    {
        std::size_t index;
        int score;
    };
    static constexpr Shortcut default_shortcut{.key = pico::Key::P, .ctrl = true, .shift = true};
    Shortcut shortcut = default_shortcut;
    std::string query;
    std::vector<Match> matches;
    int cursor = 0;
    std::size_t count = 0;
};

PICO_API std::optional<std::size_t> command_palette(CommandPalette& palette, std::span<const Command> commands,
                                                    bool request_open = false);
}
