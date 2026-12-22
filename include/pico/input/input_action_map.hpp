#pragma once

#include <pico/core/api.hpp>
#include <pico/input/input_action.hpp>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class InputSystem;

class PICO_API InputActionMap
{
public:
    InputActionMap(const InputActionMap&) = delete;
    InputActionMap& operator=(const InputActionMap&) = delete;

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] InputSystem& system() const noexcept { return system_; }

    InputAction& add_action(std::string name, ActionType type = ActionType::BUTTON);
    [[nodiscard]] InputAction* find_action(std::string_view name) const noexcept;
    [[nodiscard]] InputAction& action(std::string_view name) const;
    [[nodiscard]] std::size_t action_count() const noexcept { return actions_.size(); }
    [[nodiscard]] InputAction& action_at(std::size_t index) const;
    void remove_action(std::string_view name);

    void enable() noexcept { enabled_ = true; }
    void disable();
    [[nodiscard]] bool enabled() const noexcept { return enabled_; }

private:
    friend class InputSystem;

    InputActionMap(InputSystem& system, std::string name);

    InputSystem& system_;
    std::string name_;
    std::vector<std::unique_ptr<InputAction>> actions_;
    bool enabled_ = true;
};

}
