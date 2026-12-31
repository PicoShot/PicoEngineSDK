#pragma once

#include <pico/core/api.hpp>
#include <pico/input/key.hpp>
#include <pico/input/mouse_button.hpp>
#include <pico/math/types.hpp>
#include <pico/window/window_types.hpp>

#include <string>

namespace pico
{

struct ScriptedKeyModifiers
{
    bool ctrl = false;
    bool shift = false;
    bool alt = false;
};

class PICO_API ScriptedInput
{
public:
    explicit ScriptedInput(WindowId window) noexcept : window_(window) {}

    void move_mouse(const Vec2& position);
    void set_button(MouseButton button, bool down);
    void scroll(const Vec2& amount);
    void set_key(Key key, bool down);
    void type_text(std::string text);

private:
    WindowId window_{};
    Vec2 position_{0.0f};
    ScriptedKeyModifiers modifiers_;
    std::string typed_text_;
};

}
