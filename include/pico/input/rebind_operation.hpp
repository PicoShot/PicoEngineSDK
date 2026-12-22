#pragma once

#include <pico/core/api.hpp>
#include <pico/input/input_control.hpp>

#include <cstddef>
#include <functional>
#include <vector>

namespace pico
{

class InputAction;

class PICO_API RebindOperation
{
public:
    using Callback = std::function<void(RebindOperation&)>;

    RebindOperation(const RebindOperation&) = delete;
    RebindOperation& operator=(const RebindOperation&) = delete;

    RebindOperation& with_cancel_control(InputControl control);
    RebindOperation& with_any_scheme(bool any_scheme = true);
    RebindOperation& with_excluded_control(InputControl control);
    RebindOperation& on_complete(Callback callback);
    RebindOperation& on_cancel(Callback callback);

    [[nodiscard]] InputAction& action() const noexcept { return action_; }
    [[nodiscard]] std::size_t binding_index() const noexcept { return binding_; }
    [[nodiscard]] std::size_t part_index() const noexcept { return part_; }
    [[nodiscard]] InputControl selected_control() const noexcept { return selected_; }

private:
    friend class InputSystem;

    RebindOperation(InputAction& action, std::size_t binding, std::size_t part);

    [[nodiscard]] bool accepts(InputControl candidate) const noexcept;

    InputAction& action_;
    std::size_t binding_;
    std::size_t part_;
    bool expects_vector_ = false;
    InputScheme scheme_ = InputScheme::KEYBOARD_MOUSE;
    bool any_scheme_ = false;
    InputControl cancel_control_ = Key::ESCAPE;
    std::vector<InputControl> excluded_;
    InputControl selected_;
    Callback on_complete_;
    Callback on_cancel_;
};

}
