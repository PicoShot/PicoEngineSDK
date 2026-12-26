#pragma once

#include <pico/core/api.hpp>
#include <pico/input/detail/input_backend.hpp>
#include <pico/input/input_system.hpp>

#include <memory>
#include <vector>

namespace pico
{

class PICO_API HostedInput final : private detail::InputBackend
{
public:
    explicit HostedInput(InputSystem& host);
    ~HostedInput() override;

    HostedInput(const HostedInput&) = delete;
    HostedInput& operator=(const HostedInput&) = delete;

    [[nodiscard]] InputSystem& system() noexcept { return *system_; }
    [[nodiscard]] const InputSystem& system() const noexcept { return *system_; }

    void set_active(bool active);
    [[nodiscard]] bool active() const noexcept { return active_; }
    void set_pointer_inside(bool inside) noexcept { pointer_inside_ = inside; }
    [[nodiscard]] bool holds_cursor() const noexcept;

    void handle_event(const Event& event);
    void update();
    void reset();

private:
    [[nodiscard]] bool accepts(const Event& event) const;

    [[nodiscard]] std::optional<detail::GamepadInfo> open_gamepad(GamepadId id) override;
    void close_gamepad(GamepadId id) override;
    [[nodiscard]] Result<> rumble(GamepadId id, float low, float high, float seconds) override;
    [[nodiscard]] Result<> rumble_triggers(GamepadId id, float left, float right, float seconds) override;
    void apply_cursor_mode(CursorMode mode) override;
    [[nodiscard]] std::string key_name(Key key) const override;

    InputSystem& host_;
    detail::InputBackend& devices_;
    std::vector<Event> pending_events_;
    bool active_ = false;
    bool pointer_inside_ = false;
    bool release_pending_ = false;
    std::unique_ptr<InputSystem> system_;
};

}
