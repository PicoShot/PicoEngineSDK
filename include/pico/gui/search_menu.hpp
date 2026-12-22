#pragma once

#include <pico/core/api.hpp>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico::gui
{
struct SearchMenuItem
{
    std::string_view label;
    std::string_view category{};
    const char* icon = nullptr;
};

struct SearchMenuOptions
{
    const char* placeholder = "Search...";
    const char* empty = "No items available";
};

struct SearchMenu
{
    struct Row
    {
        std::size_t index;
        std::size_t category_end = 0;
    };
    std::string query, path;
    std::vector<Row> rows;
    int cursor = 0;
    float slide = 0;
    bool refocus = false;
};

PICO_API std::optional<std::size_t> search_menu(SearchMenu& menu, std::span<const SearchMenuItem> items,
                                                SearchMenuOptions options = {});
}
