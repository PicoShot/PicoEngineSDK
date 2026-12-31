#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>

#include <string>

namespace pico::gui
{

struct PathFieldResult
{
    Interaction input;
    bool browse = false;
};

PICO_API PathFieldResult path_field(const char* label, std::string& path, const char* placeholder = "");

}
