#pragma once

#include <pico/core/api.hpp>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico::gui
{
struct AssetPickerItem
{
    std::string_view path;
    const char* type = "File";
    const char* icon = nullptr;
};

struct AssetPicker
{
    std::string query;
    std::vector<const char*> types;
    std::vector<std::size_t> matches;
    std::size_t source_count = 0;
    int type = 0;
    int cursor = 0;
    bool refocus = false;
};

PICO_API std::optional<std::size_t> asset_picker(AssetPicker& picker, std::span<const AssetPickerItem> items,
                                                 std::optional<std::size_t> selected = {});
}
