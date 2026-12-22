#pragma once

#include <pico/core/api.hpp>
#include <span>
#include <optional>
#include <pico/gui/core/options.hpp>
namespace pico::gui
{
PICO_API void same_line();
PICO_API void spacing();
PICO_API void separator();
PICO_API void heading(const char* label);
PICO_API void align_text_to_frame_padding();
PICO_API void dummy(glm::vec2 extent);
PICO_API glm::vec2 calc_text_size(const char* text);
PICO_API glm::vec2 get_content_region_avail();
PICO_API glm::vec2 get_cursor_screen_pos();
PICO_API glm::vec2 get_mouse_pos();
PICO_API float get_cursor_pos_x();
PICO_API void set_cursor_pos_x(float x);
PICO_API float get_font_size();
PICO_API float get_text_line_height();
PICO_API float get_text_line_height_with_spacing();
PICO_API double get_time();
PICO_API bool is_item_hovered(Hover flags = {});
PICO_API bool is_item_clicked();
PICO_API bool is_item_chosen();
PICO_API bool is_item_active();
PICO_API bool is_item_visible();
PICO_API bool is_key_pressed(Key key, bool repeat = false);
PICO_API void set_next_frame_want_capture_mouse(bool capture);
PICO_API void set_next_frame_want_capture_keyboard(bool capture);
PICO_API void push_style_var(Style property, glm::vec2 value);
PICO_API void pop_style_var();
PICO_API void push_style_color(Color role, glm::vec4 value);
PICO_API void pop_style_color();
PICO_API glm::vec4 style_color(Color role);
PICO_API std::uint32_t packed_color(Color role);
PICO_API void progress_bar(float fraction, glm::vec2 extent = {-1, 0}, const char* overlay = nullptr);
enum class PlotStyle
{
    Line,
    Bars
};
struct PlotOptions
{
    PlotStyle style = PlotStyle::Line;
    glm::vec2 extent{-1, 112};
    const char* unit = "";
    int offset{};
    std::optional<glm::vec2> range{};
};
PICO_API std::optional<std::size_t> plot(const char* label, std::span<const float> values, PlotOptions options = {});
PICO_API void plot_lines(const char* label, const float* values, int count, int offset, const char* overlay, float min,
                         float max, glm::vec2 extent);
}
