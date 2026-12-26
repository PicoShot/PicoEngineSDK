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

    void start_systems();
    void stop_systems();

    [[nodiscard]] bool has_gui() const noexcept { return running_ && module_.gui_count() > 0; }
    void draw_gui();

    [[nodiscard]] std::vector<const ComponentInfo*> components() const;
    [[nodiscard]] GameData& data() noexcept { return data_; }
    [[nodiscard]] const GameModule& module() const noexcept { return module_; }

private:
    GameRuntime(ComponentRegistry& components, const GameContext& context);

    void reset_time() const noexcept;
    void forget_prefabs() const;

    ComponentRegistry& components_;
    ComponentRegistry::Checkpoint engine_components_;
    GameData data_;
    GameContext context_;
    Spawner spawner_;
    detail::GameStorageScope storage_;
    GameModule module_;
    std::vector<std::unique_ptr<GameGui>> guis_;
    bool running_ = false;
};

}
