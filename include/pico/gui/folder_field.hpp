#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/types.hpp>

#include <string>

namespace pico::gui
{

struct FolderFieldResult
{
    Interaction input;
    bool browse = false;
};

PICO_API FolderFieldResult folder_field(const char* label, std::string& folder, const char* placeholder = "");

}
