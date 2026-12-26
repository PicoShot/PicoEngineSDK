#pragma once

#include <pico/events/event.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

void send_gui_event(const Event& event, Vec2 gui_origin);
void send_gui_pointer_left();
void release_gui_controls();

}
