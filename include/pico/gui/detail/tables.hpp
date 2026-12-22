#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/options.hpp>
namespace pico::gui
{
PICO_API bool begin_table(const char* name, int columns, Table flags = {}, glm::vec2 extent = {}, float width = 0);
PICO_API void end_table();
PICO_API void table_setup_column(const char* label, Column flags = {}, float width = 0, std::uint32_t id = 0);
PICO_API void table_setup_scroll_freeze(int columns, int rows);
PICO_API void table_headers_row();
PICO_API void table_next_row();
PICO_API bool table_next_column();
PICO_API bool table_set_column_index(int column);
}
