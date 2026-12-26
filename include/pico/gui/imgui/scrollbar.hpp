#pragma once

namespace pico::gui::detail
{
void set_overlay_scrollbars_enabled(bool enabled);
bool overlay_scrollbars_enabled();
void reserve_scrollbar_space();
void draw_overlay_scrollbars();
}
