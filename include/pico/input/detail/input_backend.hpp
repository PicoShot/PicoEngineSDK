#pragma once

#include <pico/core/result.hpp>
#include <pico/input/cursor_mode.hpp>
#include <pico/input/gamepad_types.hpp>
#include <pico/input/key.hpp>

#include <optional>
#include <string>

namespace pico::detail
{

struct GamepadInfo
{
    std::string name;
    GamepadLayout layout = GamepadLayout::XBOX;
};

class InputBackend
{
public:
    virtual ~InputBackend() = default;

    [[nodiscard]] virtual std::optional<GamepadInfo> open_gamepad(GamepadId id) = 0;
    virtual void close_gamepad(GamepadId id) = 0;
    [[nodiscard]] virtual Result<> rumble(GamepadId id, float low, float high, float seconds) = 0;
    [[nodiscard]] virtual Result<> rumble_triggers(GamepadId id, float left, float right, float seconds) = 0;
    virtual void apply_cursor_mode(CursorMode mode) = 0;
    [[nodiscard]] virtual std::string key_name(Key key) const = 0;
};

}
