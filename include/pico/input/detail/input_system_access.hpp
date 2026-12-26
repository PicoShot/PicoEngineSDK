#pragma once

#include <pico/input/input_system.hpp>

#include <memory>

namespace pico::detail
{

struct InputSystemAccess
{
    [[nodiscard]] static std::unique_ptr<InputSystem> create(InputBackend& backend)
    {
        return std::unique_ptr<InputSystem>(new InputSystem(backend));
    }
    static void begin_frame(InputSystem& input, double seconds) { input.begin_frame(seconds); }
    static void handle_event(InputSystem& input, const Event& event) { input.handle_event(event); }
    static void update(InputSystem& input) { input.update(); }
    static void release_controls(InputSystem& input) { input.release_controls(); }
    [[nodiscard]] static InputBackend& backend(InputSystem& input) noexcept { return input.backend_; }
};

}
