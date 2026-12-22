#pragma once

#include <pico/core/result.hpp>

#include <cstddef>
#include <vector>

struct ImFontAtlas;

namespace pico
{
class FileSystem;
}

namespace pico::detail
{

struct DebugUiFonts
{
    std::vector<std::byte> text;
    std::vector<std::byte> icons;
};

[[nodiscard]] Result<DebugUiFonts> load_debug_ui_fonts(const FileSystem& files, ImFontAtlas& atlas);

}
