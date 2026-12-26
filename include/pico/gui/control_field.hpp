#pragma once

#include <pico/core/api.hpp>

#include <cstdint>
#include <string_view>

namespace pico::gui
{

enum class ControlFieldAction : std::uint8_t
{
    NONE,
    CHOOSE,
    LISTEN,
};

struct ControlFieldOptions
{
    const char* icon = nullptr;
    bool listening = false;
};

[[nodiscard]] PICO_API ControlFieldAction control_field(const char* label, std::string_view control,
                                                        ControlFieldOptions options = {});

}
