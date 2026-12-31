#pragma once

#include <pico/reflection/describe.hpp>

#include <string_view>

namespace pico::collider_hints
{

inline constexpr std::string_view REPORT_CONTACTS_TOOLTIP =
    "Lets game code read what this touches and how hard it hits";
inline constexpr reflect::FieldHints REPORT_CONTACTS{.shown_when = reflect::when_not("is_trigger"),
                                                     .tooltip = REPORT_CONTACTS_TOOLTIP};

}
