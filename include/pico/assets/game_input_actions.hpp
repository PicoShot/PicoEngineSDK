#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>

#include <cstdint>

namespace pico
{

class InputActionsAssets;
class InputSystem;

class PICO_API GameInputActions
{
public:
    GameInputActions(InputSystem& input, InputActionsAssets& assets) noexcept : input_(input), assets_(assets) {}
    ~GameInputActions() { stop(); }

    GameInputActions(const GameInputActions&) = delete;
    GameInputActions& operator=(const GameInputActions&) = delete;

    void start(AssetId actions);
    void update();
    void stop();

private:
    void load();

    InputSystem& input_;
    InputActionsAssets& assets_;
    AssetId actions_;
    std::uint64_t loaded_revision_ = 0;
};

}
