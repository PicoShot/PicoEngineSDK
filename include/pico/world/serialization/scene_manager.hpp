#pragma once

#include <pico/assets/asset_manager.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/scene_id.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>
#include <pico/world/serialization/scene_content.hpp>
#include <pico/world/serialization/scene_loader.hpp>
#include <pico/world/serialization/scene_memory.hpp>
#include <pico/world/serialization/scene_spawner.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class ComponentRegistry;
class JobSystem;
class World;

enum class SceneState : std::uint8_t
{
    UNLOADED,
    LOADING,
    READY,
    ACTIVE,
    ASLEEP,
};

struct LoadedLevel
{
    SceneId id = SceneId::GAME;
    std::string_view path;
    SceneState state = SceneState::READY;
};

class PICO_API SceneManager
{
public:
    static constexpr std::size_t MAX_LOADED_SCENES = 64;

    SceneManager(World& world, AssetManager& assets, const ComponentRegistry& components, JobSystem& jobs,
                 const SceneContentServices& services = {});
    ~SceneManager();

    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;

    void load(AssetKey scene);
    void preload(AssetKey scene);
    void enter(AssetKey scene);
    void leave();
    void unload(AssetKey scene);
    void forget(AssetKey scene);
    void forget_all();

    void set_spawn_limits_per_frame(const SpawnLimits& limits) noexcept { spawn_limits_ = limits; }
    [[nodiscard]] const SpawnLimits& spawn_limits_per_frame() const noexcept { return spawn_limits_; }

    void hold_switch(bool held) noexcept { switch_held_ = held; }
    [[nodiscard]] bool ready_to_switch() const;

    [[nodiscard]] SceneState state(AssetKey scene) const;
    [[nodiscard]] std::vector<LoadedLevel> loaded_scenes() const;
    [[nodiscard]] bool loading() const noexcept { return destination_.has_value(); }
    [[nodiscard]] bool can_leave() const noexcept { return !way_back_.empty(); }
    [[nodiscard]] std::string_view active_path() const noexcept;

    [[nodiscard]] Result<> start(std::string_view first_scene, std::string_view game_scene);
    [[nodiscard]] Result<> start_from_open_scene(std::string_view open_scene, std::string_view game_scene);
    [[nodiscard]] Result<bool> update();
    void stop();

    [[nodiscard]] SceneContent* active_content() noexcept;
    [[nodiscard]] const SceneContentServices& content_services() const noexcept { return services_; }

private:
    enum class Route : std::uint8_t
    {
        REPLACE,
        ENTER,
        LEAVE,
    };

    struct Level;

    struct Destination
    {
        Route route = Route::REPLACE;
        AssetKey requested;
        std::optional<SceneId> scene;
        bool cancel_with_switch = false;
    };

    [[nodiscard]] Level* find_level(AssetKey scene) const;
    [[nodiscard]] Level* find_level(SceneId scene) const noexcept;
    [[nodiscard]] SceneState state_of(const Level& level) const noexcept;
    void go_to(Route route, AssetKey requested, const Level* loaded);
    void set_destination(std::optional<Destination> destination);
    [[nodiscard]] bool is_destination(AssetKey scene) const;
    [[nodiscard]] bool is_destination(const Level& level) const noexcept;

    [[nodiscard]] Result<> request_game_scene(std::string_view path);
    [[nodiscard]] Result<> spawn_game_scene();
    [[nodiscard]] Result<> receive_loaded_scene();
    [[nodiscard]] Result<> add_level(LoadedScene loaded);
    void prepare_pipelines();
    [[nodiscard]] Result<> advance_spawning();
    [[nodiscard]] Level* find_next_to_spawn() const noexcept;
    void abandon(Level& level);
    [[nodiscard]] Result<bool> switch_scene();
    void remember(const Level& level);
    void forget(Level& level);
    [[nodiscard]] bool was_restarted(const Level& level) const;
    void update_way_back(Route route, SceneId previous, SceneId next);
    void destroy_level(SceneId scene);
    void destroy_unloaded_levels();
    void destroy_other_levels(SceneId kept);

    World& world_;
    AssetManager& assets_;
    const ComponentRegistry& components_;
    SceneContentServices services_;
    SceneMemories memories_;
    SceneLoader loader_;
    std::optional<SceneBlueprint> waiting_game_scene_;
    SceneContent game_content_;
    std::vector<std::unique_ptr<Level>> levels_;
    std::vector<SceneId> way_back_;
    std::optional<Destination> destination_;
    SpawnLimits spawn_limits_;
    bool running_ = false;
    bool switch_held_ = false;
};

}
