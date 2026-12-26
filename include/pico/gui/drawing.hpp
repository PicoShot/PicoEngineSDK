#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/gui/core/options.hpp>
#include <pico/gui/image_ref.hpp>
#include <memory>
#include <optional>
namespace pico::gui
{
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 1, 2)]]
#endif
PICO_API void textf(const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 1, 2)]]
#endif
PICO_API void text_disabled(const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 2, 3)]]
#endif
PICO_API void text_colored(glm::vec4 color, const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 1, 2)]]
#endif
PICO_API void text_wrapped(const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 1, 2)]]
#endif
PICO_API void tooltipf(const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 1, 2)]]
#endif
PICO_API void item_tooltip(const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 3, 4)]]
#endif
PICO_API bool tree_node(const char* id, Tree flags, const char* format, ...);
#if defined(__clang__) || defined(__GNUC__)
[[gnu::format(printf, 3, 4)]]
#endif
PICO_API bool tree_node(const void* id, Tree flags, const char* format, ...);

struct Metrics
{
    float framerate, indent_spacing, scrollbar_size;
    glm::vec2 framebuffer_scale;
    bool wants_text;
};
PICO_API Metrics metrics();
struct Sort
{
    std::uint32_t column;
    bool ascending, dirty;
};
PICO_API std::optional<Sort> table_sort();
class PICO_API TextFilter
{
public:
    TextFilter();
    ~TextFilter();
    void draw(const char* id, const char* hint);
    bool matches(const char* name) const;
    bool active() const;
    void clear();

private:
    struct State;
    std::unique_ptr<State> state_;
};
struct Canvas
{
    PICO_API void rect(glm::vec2 a, glm::vec2 b, std::uint32_t color, float rounding = 0) const;
    PICO_API void fill_rect(glm::vec2 a, glm::vec2 b, std::uint32_t color, float rounding = 0) const;
    PICO_API void label(glm::vec2 position, std::uint32_t color, const char* text) const;
    PICO_API void glyph(glm::vec2 center, float size, std::uint32_t color, const char* icon) const;
    PICO_API void image(ImageRef image, glm::vec2 a, glm::vec2 b) const;
    PICO_API void line(glm::vec2 a, glm::vec2 b, std::uint32_t color, float thickness = 1) const;
};
constexpr std::uint32_t rgba(std::uint32_t r, std::uint32_t g, std::uint32_t b, std::uint32_t a = 255)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}
using DockId = std::uint32_t;
struct DockOptions
{
    bool no_tab_bar = false;
};
PICO_API DockId dock_root(const char* title, bool reset, DockOptions options = {});
PICO_API DockId split_dock(DockId& center, Direction direction, float ratio);
PICO_API void dock_window(const char* name, DockId target);
PICO_API void finish_dock(DockId root);
PICO_API void show_dock(const char* name, DockOptions options = {});
PICO_API std::optional<Rect> visible_window_framebuffer_rect(const char* name);
PICO_API bool focus_window(const char* name);
}
