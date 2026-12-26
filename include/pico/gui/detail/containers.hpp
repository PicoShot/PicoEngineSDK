#pragma once

#include <pico/core/api.hpp>
#include <pico/gui/core/options.hpp>
namespace pico::gui
{
PICO_API bool begin_window(const char* title, bool* open = nullptr, Window flags = {});
PICO_API void initial_window_size(glm::vec2 size);
PICO_API void initial_window_position(glm::vec2 position);
PICO_API bool is_window_docked();
PICO_API bool dock_tab_double_clicked();
PICO_API void end_window();
PICO_API bool begin_combo(const char* label, const char* preview);
PICO_API void end_combo();
PICO_API void begin_disabled(bool disabled = true);
PICO_API void end_disabled();
PICO_API bool begin_main_menu_bar();
PICO_API void end_main_menu_bar();
PICO_API bool begin_menu(const char* title);
struct MenuItemOptions
{
    const char* icon{};
    const char* shortcut{};
    bool checked{};
    bool enabled{true};
};
PICO_API bool menu_item(const char* label, MenuItemOptions options = {});
namespace detail
{
PICO_API bool begin_context_menu();
PICO_API bool begin_context_menu(const char* id);
PICO_API bool begin_window_context_menu();
PICO_API void end_context_menu();
}
PICO_API void end_menu();
PICO_API bool begin_popup(const char* name);
PICO_API bool begin_popup_context_item(const char* id = nullptr);
enum class PopupAlign
{
    Left,
    Right,
    Cursor
};
PICO_API void open_popup(const char* name, PopupAlign align = PopupAlign::Left);
PICO_API void end_popup();
struct TabOptions
{
    const char* icon{};
    bool* open = nullptr;
    bool unsaved = false;
    bool disabled = false;
};
PICO_API bool begin_tab_bar(const char* name);
PICO_API void end_tab_bar();
PICO_API bool begin_tab_item(const char* name, TabOptions options = {});
PICO_API void end_tab_item();
PICO_API bool begin_tooltip();
PICO_API bool begin_item_tooltip();
PICO_API void end_tooltip();
PICO_API bool collapsing_header(const char* label, Tree flags = {});
PICO_API bool tree_node(const char* label, Tree flags = {});
PICO_API void tree_pop();
PICO_API void set_next_item_open(bool open);
PICO_API void push_id(int id);
PICO_API void push_id(const void* id);
PICO_API void push_id(const char* first, const char* last);
PICO_API void pop_id();
PICO_API void indent(float amount);
PICO_API void unindent(float amount);
PICO_API bool is_item_toggled_open();
PICO_API bool is_window_appearing();
}
