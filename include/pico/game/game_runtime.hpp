#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/game/detail/game_storage_scope.hpp>
#include <pico/game/game_context.hpp>
#include <pico/game/game_module.hpp>
#include <pico/world/component_registry.hpp>

#include <memory>
#include <vector>

namespace pico
{

class GameLibrary;

class PICO_API GameRuntime
{
public:
    [[nodiscard]] static Result<std::unique_ptr<GameRuntime>> create(const GameLibrary& library,
                                                                     ComponentRegistry& components,
                                                                     const GameContext& context);
    ~GameRuntime();

    GameRuntime(const GameRuntime&) = delete;
    GameRuntime& operator=(const GameRuntime&) = delete;

    void start_systems() { module_.start_systems(context_); }

    [[nodiscard]] std::vector<const ComponentInfo*> components() const;
    [[nodiscard]] const GameModule& module() const noexcept { return module_; }

private:
    GameRuntime(ComponentRegistry& components, const GameContext& context);

    ComponentRegistry& components_;
    ComponentRegistry::Checkpoint engine_components_;
    GameContext context_;
    detail::GameStorageScope storage_;
    GameModule module_;
};

}
