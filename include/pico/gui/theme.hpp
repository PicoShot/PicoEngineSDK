#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

namespace pico::gui
{
constexpr glm::vec4 theme_rgb(int r, int g, int b)
{
    return {float(r) / 255.f, float(g) / 255.f, float(b) / 255.f, 1.f};
}

struct ThemePalette
{
    glm::vec4 text = theme_rgb(211, 211, 211);
    glm::vec4 muted = theme_rgb(166, 166, 166);
    glm::vec4 chrome = theme_rgb(12, 12, 12);
    glm::vec4 panel = theme_rgb(26, 26, 26);
    glm::vec4 popup = theme_rgb(31, 31, 31);
    glm::vec4 tooltip = theme_rgb(18, 18, 18);
    glm::vec4 border = theme_rgb(15, 15, 15);
    glm::vec4 field = theme_rgb(18, 18, 18);
    glm::vec4 field_hover = theme_rgb(23, 23, 23);
    glm::vec4 field_active = theme_rgb(14, 14, 14);
    glm::vec4 button = theme_rgb(44, 44, 44);
    glm::vec4 button_hover = theme_rgb(58, 58, 58);
    glm::vec4 button_active = theme_rgb(34, 34, 34);
    glm::vec4 header = theme_rgb(36, 36, 36);
    glm::vec4 header_hover = theme_rgb(46, 46, 46);
    glm::vec4 scrollbar{.62f, .62f, .66f, 1};
    glm::vec4 scrollbar_hover{.8f, .8f, .85f, 1};
    glm::vec4 success{.46f, .84f, .61f, 1};
    glm::vec4 warning{1, .76f, .38f, 1};
    glm::vec4 error{1, .55f, .54f, 1};
    bool operator==(const ThemePalette&) const = default;
};

struct CanvasPalette
{
    glm::vec4 background = theme_rgb(12, 12, 12);
    glm::vec4 raised = theme_rgb(18, 18, 18);
    glm::vec4 ruler = theme_rgb(20, 20, 20);
    glm::vec4 group = theme_rgb(23, 23, 23);
    glm::vec4 outline = theme_rgb(46, 46, 46);
    glm::vec4 shadow = theme_rgb(6, 6, 6);
    glm::vec4 grid{1, 1, 1, 1};
    glm::vec4 text = theme_rgb(211, 211, 211);
    glm::vec4 strong = theme_rgb(236, 236, 236);
    glm::vec4 muted = theme_rgb(166, 166, 166);
    glm::vec4 tick = theme_rgb(184, 184, 184);
    glm::vec4 axis_x = theme_rgb(246, 86, 89);
    glm::vec4 axis_y = theme_rgb(125, 220, 95);
    glm::vec4 axis_z = theme_rgb(71, 163, 255);
    glm::vec4 axis_w{.68f, .45f, .82f, 1};
    glm::vec4 highlight = theme_rgb(255, 205, 64);
    bool operator==(const CanvasPalette&) const = default;
};

struct ButtonDimensions
{
    float minimum_width;
    float vertical_padding;
    float horizontal_padding;
};

struct ThemeMetrics
{
    glm::vec2 window_padding{7, 6};
    glm::vec2 frame_padding{6, 4};
    glm::vec2 cell_padding{5, 3};
    glm::vec2 spacing{6, 4};
    glm::vec2 inner_spacing{4, 2};
    float indent = 14;
    float scrollbar = 10;
    float scrollbar_padding = 2;
    float grip = 9;
    float dock_separator = 4;
    float tab_rounding = 4;
    float popup_rounding = 3;
    glm::vec2 tab_padding{7, 5};
    glm::vec2 hud_padding{8, 4};
    float scrollbar_thumb = 24;
    float scrollbar_track = 7;
    float scrollbar_idle = 4;
    float overlay_header = 22;
    float overlay_button = 18;
    float overlay_padding = 6;
    float overlay_gap = 6;
    ButtonDimensions small{64, 2, 6};
    ButtonDimensions medium{100, 4, 8};
    ButtonDimensions large{128, 8, 12};
};

struct ThemeMotion
{
    float press = .045f;
    float release = .095f;
    float row_press = .07f;
    float field_press = .08f;
    float grip = .09f;
    float field_hover = .10f;
    float hover = .11f;
    float selection = .12f;
    float slide = .13f;
    float toggle = .14f;
    float reveal = .16f;
    float scroll_idle = 1.1f;
    float scroll_reveal = .18f;
    float toast = .17f;
    float dialog = .18f;
    float camera = .24f;
    float spinner = .9f;
    float progress = 1.5f;
    float tooltip_delay = .45f;
};

struct Theme
{
    glm::vec4 primary{0.055f, 0.345f, 0.565f, 1};
    glm::vec4 danger{0.60f, 0.22f, 0.20f, 1};
    glm::vec4 accent{0.392f, 0.729f, 0.961f, 1};
    float rounding = 2;
    float motion_scale = 1;
    ThemePalette palette{};
    CanvasPalette canvas{};
    ThemeMetrics metrics{};
    ThemeMotion motion{};
};
}
