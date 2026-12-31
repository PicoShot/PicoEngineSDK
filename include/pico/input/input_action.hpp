#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/core/signal.hpp>
#include <pico/input/action_type.hpp>
#include <pico/input/input_binding.hpp>
#include <pico/input/input_interaction.hpp>
#include <pico/input/input_processor.hpp>

#include <cstdint>
#include <functional>
#include <initializer_list>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

namespace pico
{

class InputAction;
class InputActionMap;
class InputSystem;
class RebindOperation;
struct InputActionDocument;

enum class ActionPhase : std::uint8_t
{
    DISABLED,
    WAITING,
    STARTED,
    PERFORMED,
    CANCELED,
};

struct ActionContext
{
    InputAction& action;
    ActionPhase phase;
    double time;
    InputControl control;

    template <class T> [[nodiscard]] T read() const;
};

class PICO_API BindingBuilder
{
public:
    BindingBuilder& with_processor(InputProcessor processor);
    [[nodiscard]] std::size_t index() const noexcept { return index_; }
    [[nodiscard]] InputAction& action() const noexcept { return action_; }

private:
    friend class InputAction;

    BindingBuilder(InputAction& action, std::size_t index) noexcept : action_(action), index_(index) {}

    InputAction& action_;
    std::size_t index_;
};

class PICO_API InputAction
{
public:
    using Callback = std::function<void(const ActionContext&)>;

    InputAction(const InputAction&) = delete;
    InputAction& operator=(const InputAction&) = delete;

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] std::string path() const;
    [[nodiscard]] StringId path_id() const noexcept;
    [[nodiscard]] ActionType type() const noexcept { return type_; }
    [[nodiscard]] InputActionMap& map() const noexcept { return map_; }

    BindingBuilder add_binding(InputControl control);
    BindingBuilder add_composite_1d(InputControl negative, InputControl positive);
    BindingBuilder add_composite_2d(InputControl up, InputControl down, InputControl left, InputControl right);
    BindingBuilder add_modifier_binding(InputControl modifier, InputControl button);
    BindingBuilder add_modifier_binding(InputControl modifier1, InputControl modifier2, InputControl button);
    void remove_binding(std::size_t index);

    InputAction& with_interaction(InputInteraction interaction);
    InputAction& with_processor(InputProcessor processor);
    InputAction& with_press_point(float press_point);
    [[nodiscard]] const InputInteraction& interaction() const noexcept { return interaction_; }
    [[nodiscard]] std::span<const InputProcessor> processors() const noexcept { return processors_; }
    [[nodiscard]] float press_point() const noexcept;

    void enable() noexcept { enabled_ = true; }
    void disable();
    [[nodiscard]] bool enabled() const noexcept;

    [[nodiscard]] Subscription on_started(Callback callback) { return started_.connect(std::move(callback)); }
    [[nodiscard]] Subscription on_performed(Callback callback) { return performed_.connect(std::move(callback)); }
    [[nodiscard]] Subscription on_canceled(Callback callback) { return canceled_.connect(std::move(callback)); }

    [[nodiscard]] bool is_pressed() const noexcept { return pressed_; }
    [[nodiscard]] bool was_pressed() const noexcept;
    [[nodiscard]] bool was_released() const noexcept;
    [[nodiscard]] bool was_started() const noexcept;
    [[nodiscard]] bool was_performed() const noexcept;
    [[nodiscard]] bool was_canceled() const noexcept;

    template <class T> [[nodiscard]] T read() const noexcept
    {
        if constexpr (std::is_same_v<T, bool>)
        {
            return pressed_;
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            return type_ == ActionType::VECTOR2 ? magnitude_ : value_.x;
        }
        else if constexpr (std::is_same_v<T, Vec2>)
        {
            return value_;
        }
        else
        {
            static_assert(sizeof(T) == 0, "InputAction::read() supports bool, float, and Vec2");
        }
    }
    [[nodiscard]] float magnitude() const noexcept { return magnitude_; }
    [[nodiscard]] ActionPhase phase() const noexcept;
    [[nodiscard]] float interaction_progress() const noexcept;
    [[nodiscard]] InputControl active_control() const noexcept { return active_control_; }

    [[nodiscard]] std::size_t binding_count() const noexcept { return bindings_.size(); }
    [[nodiscard]] const InputBinding& binding(std::size_t index) const;
    [[nodiscard]] std::optional<std::size_t> find_binding(InputScheme scheme) const noexcept;

    void apply_binding_override(std::size_t binding, std::size_t part, InputControl control);
    void remove_binding_override(std::size_t binding, std::size_t part);
    void remove_binding_overrides() noexcept;
    RebindOperation& start_rebinding(std::size_t binding = 0, std::size_t part = 0);

    [[nodiscard]] std::string binding_display_string(std::size_t binding) const;
    [[nodiscard]] std::string display_string(InputScheme scheme) const;
    [[nodiscard]] std::string display_string() const;

private:
    friend class InputActionMap;
    friend class InputSystem;
    friend class BindingBuilder;

    InputAction(InputActionMap& map, std::string name, ActionType type);

    BindingBuilder add_parts(BindingType type, std::initializer_list<InputControl> controls);
    [[nodiscard]] InputSystem& system() const noexcept;
    [[nodiscard]] bool uses_control(InputControl source) const noexcept;

    void load(const InputActionDocument& document);
    void keep_overrides_of(const std::vector<InputBinding>& previous, std::vector<InputBinding>& bindings) const;

    void evaluate();
    [[nodiscard]] Vec2 evaluate_binding(std::size_t index, InputControl& control);
    void run_interaction(bool press_edge, bool release_edge, bool value_changed);
    void reset();
    bool start();
    bool perform(bool stay_performed);
    bool cancel();
    bool notify(Signal<const ActionContext&>& signal, ActionPhase phase);

    InputActionMap& map_;
    AssetId id_;
    std::string name_;
    ActionType type_;
    std::vector<InputBinding> bindings_;
    std::vector<bool> modifier_armed_;
    std::vector<InputProcessor> processors_;
    InputInteraction interaction_;
    float press_point_ = -1.0f;
    bool enabled_ = true;

    Vec2 value_{0.0f};
    float magnitude_ = 0.0f;
    bool pressed_ = false;
    ActionPhase phase_ = ActionPhase::WAITING;
    InputControl active_control_;
    double interaction_start_ = 0.0;
    double last_tap_release_ = 0.0;
    int tap_count_ = 0;
    std::uint64_t pressed_frame_ = 0;
    std::uint64_t released_frame_ = 0;
    std::uint64_t started_frame_ = 0;
    std::uint64_t performed_frame_ = 0;
    std::uint64_t canceled_frame_ = 0;

    Signal<const ActionContext&> started_;
    Signal<const ActionContext&> performed_;
    Signal<const ActionContext&> canceled_;
};

template <class T> T ActionContext::read() const
{
    return action.read<T>();
}

}
