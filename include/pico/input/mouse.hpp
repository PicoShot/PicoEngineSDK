#pragma once

#include <pico/core/api.hpp>
#include <pico/input/detail/input_context.hpp>
#include <pico/input/input_control.hpp>
#include <pico/math/types.hpp>
#include <pico/window/window_types.hpp>

#include <array>
#include <cstdint>

namespace pico
{

class PICO_API Mouse
{
public:
    Mouse(const Mouse&) = delete;
    Mouse& operator=(const Mouse&) = delete;

    [[nodiscard]] Vec2 position() const noexcept { return position_; }
    [[nodiscard]] WindowId window() const noexcept { return window_; }
    [[nodiscard]] Vec2 delta() const noexcept { return delta_; }
    [[nodiscard]] Vec2 scroll() const noexcept { return scroll_; }

    [[nodiscard]] bool is_down(MouseButton button) const noexcept;
    [[nodiscard]] bool was_pressed(MouseButton button) const noexcept;
    [[nodiscard]] bool was_released(MouseButton button) const noexcept;

    [[nodiscard]] Vec2 read(MouseControl control) const noexcept;

private:
    friend class InputSystem;

    explicit Mouse(const detail::InputContext& context) noexcept : context_(context) {}

    void begin_frame() noexcept;
    bool set_button(MouseButton button, bool down) noexcept;
    void move(WindowId window, Vec2 position, Vec2 screen_delta) noexcept;
    void add_scroll(Vec2 amount) noexcept { scroll_ += amount; }

    static constexpr std::size_t BUTTON_COUNT = 6;

    const detail::InputContext& context_;
    std::array<bool, BUTTON_COUNT> down_{};
    std::array<std::uint64_t, BUTTON_COUNT> press_frame_{};
    std::array<std::uint64_t, BUTTON_COUNT> release_frame_{};
    Vec2 position_{0.0f};
    Vec2 delta_{0.0f};
    Vec2 scroll_{0.0f};
    WindowId window_{};
};

}
