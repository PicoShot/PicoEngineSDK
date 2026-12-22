#pragma once

#include <pico/events/event.hpp>

namespace pico
{
class WindowSystem;
}

namespace pico::sdl
{

[[nodiscard]] std::optional<Event> translate(const SDL_Event& event, const WindowSystem& windows);

}
