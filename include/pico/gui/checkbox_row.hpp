#pragma once

#include <pico/core/api.hpp>

#include <span>

namespace pico::gui
{

struct CheckboxItem
{
    const char* label = "";
    bool* value = nullptr;
};

[[nodiscard]] PICO_API bool checkbox_row(const char* label, std::span<const CheckboxItem> items);

}
