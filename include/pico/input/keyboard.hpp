#pragma once

#include <pico/core/api.hpp>
#include <pico/input/detail/input_context.hpp>
#include <pico/input/key.hpp>

#include <array>
#include <bitset>
#include <cstdint>

namespace pico
{

class PICO_API Keyboard
{
public:
    Keyboard(const Keyboard&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;

    [[nodiscard]] bool is_down(Key key) const noexcept;
    [[nodiscard]] bool was_pressed(Key key) const noexcept;
    [[nodiscard]] bool was_released(Key key) const noexcept;
    [[nodiscard]] bool any_pressed() const noexcept { return any_press_frame_ == context_.frame; }

private:
    friend class InputSystem;

    explicit Keyboard(const detail::InputContext& context) noexcept : context_(context) {}

    bool set_key(Key key, bool down) noexcept;

    const detail::InputContext& context_;
    std::bitset<KEY_COUNT> down_;
    std::array<std::uint64_t, KEY_COUNT> press_frame_{};
    std::array<std::uint64_t, KEY_COUNT> release_frame_{};
    std::uint64_t any_press_frame_ = 0;
};

}
