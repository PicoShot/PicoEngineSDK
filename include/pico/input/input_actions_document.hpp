#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/input/action_type.hpp>
#include <pico/input/input_binding.hpp>
#include <pico/input/input_control.hpp>
#include <pico/input/input_interaction.hpp>
#include <pico/input/input_processor.hpp>

#include <string>
#include <string_view>
#include <vector>

namespace pico
{

inline constexpr std::string_view INPUT_ACTIONS_EXTENSION = ".pinput";

struct InputBindingDocument
{
    AssetId id;
    BindingType type = BindingType::CONTROL;
    std::vector<InputControl> controls;
    std::vector<InputProcessor> processors;

    bool operator==(const InputBindingDocument&) const = default;
};

struct InputActionDocument
{
    AssetId id;
    std::string name;
    ActionType type = ActionType::BUTTON;
    InputInteraction interaction;
    float press_point = 0.0f;
    std::vector<InputProcessor> processors;
    std::vector<InputBindingDocument> bindings;

    bool operator==(const InputActionDocument&) const = default;
};

struct InputMapDocument
{
    AssetId id;
    std::string name;
    bool starts_enabled = true;
    std::vector<InputActionDocument> actions;

    bool operator==(const InputMapDocument&) const = default;
};

struct InputActionsDocument
{
    std::vector<InputMapDocument> maps;

    bool operator==(const InputActionsDocument&) const = default;
};

[[nodiscard]] PICO_API Result<> check_input_name(std::string_view name);
[[nodiscard]] PICO_API Result<> check_input_actions(const InputActionsDocument& document);

}
