#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>
#include <pico/input/key.hpp>
#include <string>

namespace pico::gui
{
struct Shortcut
{
    pico::Key key = pico::Key::UNKNOWN;
    bool ctrl{}, shift{}, alt{}, super{};
    bool operator==(const Shortcut&) const = default;
};

PICO_API std::string shortcut_name(Shortcut shortcut);
PICO_API bool shortcut_pressed(Shortcut shortcut);
PICO_API bool focused_shortcut_pressed(Shortcut shortcut);
PICO_API Interaction shortcut_field(const char* label, Shortcut& shortcut);
}
