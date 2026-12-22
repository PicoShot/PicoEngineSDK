#pragma once

#include <pico/core/result.hpp>
#include <pico/window/window.hpp>

namespace pico::sdl
{

#if defined(_WIN32)
[[nodiscard]] Result<void*> win32_window_handle(const Window& window);
#endif

}
