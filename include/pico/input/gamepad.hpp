#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/input/detail/input_backend.hpp>
#include <pico/input/detail/input_context.hpp>
#include <pico/input/gamepad_types.hpp>
#include <pico/input/input_control.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <bitset>
#include <cstdint>
#include <string>

namespace pico
{

class PICO_API Gamepad
{
public:
    Gamepad(const Gamepad&) = delete;
    Gamepad& operator=(const Gamepad&) = delete;

    [[nodiscard]] GamepadId id() const noexcept { return id_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] GamepadLayout layout() const noexcept { return layout_; }

    [[nodiscard]] Vec2 left_stick() const noexcept;
    [[nodiscard]] Vec2 right_stick() const noexcept;
    [[nodiscard]] Vec2 dpad() const noexcept;
    [[nodiscard]] float left_trigger() const noexcept;
    [[nodiscard]] float right_trigger() const noexcept;

    [[nodiscard]] bool is_down(GamepadButton button) const noexcept;
    [[nodiscard]] bool was_pressed(GamepadButton button) const noexcept;
    [[nodiscard]] bool was_released(GamepadButton button) const noexcept;

    [[nodiscard]] Vec2 read(GamepadControl control) const noexcept;

    [[nodiscard]] Result<> rumble(float low_frequency, float high_frequency, float seconds);
    [[nodiscard]] Result<> rumble_triggers(float left, float right, float seconds);
    void stop_rumble();

private:
    friend class InputSystem;

    Gamepad(const detail::InputContext& context, detail::InputBackend& backend, GamepadId id, detail::GamepadInfo info);

    bool set_button(GamepadButton button, bool down) noexcept;
    void set_axis(GamepadAxis axis, float value) noexcept;
    [[nodiscard]] Vec2 stick(GamepadAxis x_axis) const noexcept;
    [[nodiscard]] float button_value(GamepadControl button) const noexcept;

    const detail::InputContext& context_;
    detail::InputBackend& backend_;
    GamepadId id_;
    std::string name_;
    GamepadLayout layout_;
    std::bitset<GAMEPAD_BUTTON_COUNT> down_;
    std::array<std::uint64_t, GAMEPAD_BUTTON_COUNT> press_frame_{};
    std::array<std::uint64_t, GAMEPAD_BUTTON_COUNT> release_frame_{};
    std::array<float, GAMEPAD_AXIS_COUNT> axes_{};
};

}
