#pragma once

struct ImGuiStyle;
struct ImVec4;
namespace pico::gui
{
struct Theme;
}

namespace pico::detail
{

void theme_colors(ImVec4* colors, const gui::Theme& theme);
void apply_debug_ui_style(ImGuiStyle& style);

}
