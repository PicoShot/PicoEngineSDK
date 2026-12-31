#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/core/result.hpp>
#include <pico/core/signal.hpp>
#include <pico/events/event.hpp>
#include <pico/input/cursor_mode.hpp>
#include <pico/input/detail/input_backend.hpp>
#include <pico/input/detail/input_context.hpp>
#include <pico/input/gamepad.hpp>
#include <pico/input/input_action_map.hpp>
#include <pico/input/input_action_path.hpp>
#include <pico/input/keyboard.hpp>
#include <pico/input/mouse.hpp>
#include <pico/input/rebind_operation.hpp>

#include <cstddef>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace pico
{

struct InputActionsDocument;

namespace detail
{
struct InputSystemAccess;
}

class PICO_API InputSystem
{
public:
    using ControlListener = std::function<bool(InputControl)>;

    ~InputSystem();

    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;

    InputActionMap& create_map(std::string name);
    [[nodiscard]] InputActionMap* find_map(std::string_view name) const noexcept;
    [[nodiscard]] InputActionMap& map(std::string_view name);
    [[nodiscard]] std::size_t map_count() const noexcept { return maps_.size(); }
    [[nodiscard]] InputActionMap& map_at(std::size_t index) const;
    void remove_map(std::string_view name);
    [[nodiscard]] InputAction* find_action(StringId path) const noexcept;
    [[nodiscard]] InputAction& action(const InputActionPath& path);

    void load_actions(const InputActionsDocument& document);
    void unload_actions();

    [[nodiscard]] Keyboard& keyboard() noexcept { return keyboard_; }
    [[nodiscard]] const Keyboard& keyboard() const noexcept { return keyboard_; }
    [[nodiscard]] Mouse& mouse() noexcept { return mouse_; }
    [[nodiscard]] const Mouse& mouse() const noexcept { return mouse_; }
    [[nodiscard]] Gamepad* gamepad() const noexcept { return current_gamepad_; }
    [[nodiscard]] std::size_t gamepad_count() const noexcept { return gamepads_.size(); }
    [[nodiscard]] Gamepad& gamepad_at(std::size_t index) const;

    [[nodiscard]] Vec2 read_control(InputControl control) const noexcept;
    [[nodiscard]] InputScheme scheme() const noexcept { return scheme_; }
    [[nodiscard]] GamepadLayout gamepad_layout() const noexcept;
    [[nodiscard]] std::string display_name(InputControl control) const;

    void set_cursor_mode(CursorMode mode);
    [[nodiscard]] CursorMode cursor_mode() const noexcept { return cursor_mode_; }
    void set_cursor_released(bool released);
    [[nodiscard]] CursorMode applied_cursor_mode() const noexcept
    {
        return cursor_released_ ? CursorMode::NORMAL : cursor_mode_;
    }

    RebindOperation& start_rebinding(InputAction& action, std::size_t binding, std::size_t part);
    void cancel_rebinding();
    [[nodiscard]] bool is_rebinding() const noexcept { return rebind_ != nullptr; }
    [[nodiscard]] const RebindOperation* rebind_operation() const noexcept { return rebind_.get(); }
    void listen_for_control(ControlListener listener);
    void stop_listening() noexcept { listener_ = nullptr; }
    [[nodiscard]] bool is_listening() const noexcept { return listener_ != nullptr; }

    [[nodiscard]] std::vector<std::byte> save_binding_overrides() const;
    [[nodiscard]] Result<> load_binding_overrides(std::span<const std::byte> data);
    void remove_binding_overrides() noexcept;

    [[nodiscard]] Subscription on_scheme_changed(std::function<void(InputScheme)> callback)
    {
        return scheme_changed_.connect(std::move(callback));
    }
    [[nodiscard]] Subscription on_gamepad_connected(std::function<void(Gamepad&)> callback)
    {
        return gamepad_connected_.connect(std::move(callback));
    }
    [[nodiscard]] Subscription on_gamepad_disconnected(std::function<void(Gamepad&)> callback)
    {
        return gamepad_disconnected_.connect(std::move(callback));
    }

    [[nodiscard]] InputSettings& settings() noexcept { return context_.settings; }
    [[nodiscard]] const InputSettings& settings() const noexcept { return context_.settings; }
    [[nodiscard]] std::uint64_t frame() const noexcept { return context_.frame; }
    [[nodiscard]] double time() const noexcept { return context_.time; }

private:
    friend class Platform;
    friend class InputActionMap;
    friend class InputAction;
    friend struct detail::InputSystemAccess;

    explicit InputSystem(detail::InputBackend& backend);

    void begin_frame(double seconds) noexcept;
    void handle_event(const Event& event);
    void update();
    void release_controls();

    void on_key(Key key, bool down);
    void on_mouse_button(MouseButton button, bool down);
    void on_gamepad_button(GamepadId id, GamepadButton button, bool down);
    void on_gamepad_axis(GamepadId id, GamepadAxis axis, float value);
    void on_focus(bool focused);
    void add_gamepad(GamepadId id);
    void remove_gamepad(GamepadId id);
    [[nodiscard]] Gamepad* find_gamepad(GamepadId id) const noexcept;

    [[nodiscard]] std::unique_ptr<InputActionMap> take_map(const InputMapDocument& document);
    [[nodiscard]] InputActionMap& missing_map(std::string_view name);
    void index_action(InputAction& action);
    void index_actions();
    void evaluate_actions_using(InputControl control);
    void evaluate_all_actions();
    void note_scheme(InputScheme scheme);
    void note_gamepad_used(Gamepad& gamepad);
    void on_control_pressed(InputControl control);
    [[nodiscard]] Vec2 read_control_unmasked(InputControl control) const noexcept;
    bool offer_rebind_candidate(InputControl control);
    void finish_rebinding(bool completed);
    void cancel_rebinding(const InputAction& action);
    void mask_until_released(InputControl control);
    void prune_masks();
    void assert_not_evaluating() const;

    detail::InputBackend& backend_;
    detail::InputContext context_;
    Keyboard keyboard_{context_};
    Mouse mouse_{context_};
    std::vector<std::unique_ptr<Gamepad>> gamepads_;
    Gamepad* current_gamepad_ = nullptr;
    std::vector<std::unique_ptr<InputActionMap>> maps_;
    std::vector<std::unique_ptr<InputActionMap>> retired_maps_;
    std::vector<std::unique_ptr<InputActionMap>> missing_maps_;
    std::unordered_map<StringId, InputAction*> actions_by_path_;
    InputScheme scheme_ = InputScheme::KEYBOARD_MOUSE;
    CursorMode cursor_mode_ = CursorMode::NORMAL;
    bool cursor_released_ = false;
    std::unique_ptr<RebindOperation> rebind_;
    ControlListener listener_;
    std::vector<InputControl> masked_;
    int evaluating_ = 0;

    Signal<InputScheme> scheme_changed_;
    Signal<Gamepad&> gamepad_connected_;
    Signal<Gamepad&> gamepad_disconnected_;
};

}
