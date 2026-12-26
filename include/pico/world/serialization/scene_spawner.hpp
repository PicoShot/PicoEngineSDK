#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/core/time_budget.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/prefab/placed_prefab_linker.hpp>
#include <pico/world/scene_id.hpp>
#include <pico/world/serialization/entity_links.hpp>
#include <pico/world/serialization/scene.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>
#include <pico/world/serialization/scene_recorder.hpp>

#include <chrono>
#include <cstddef>
#include <limits>
#include <span>
#include <vector>

namespace pico
{

class SceneModels;
class World;

struct SpawnLimits
{
    std::chrono::microseconds time{1000};
    std::size_t entities = 1000;
};

class PICO_API SpawnBudget
{
public:
    explicit SpawnBudget(const SpawnLimits& limits) noexcept : time_(limits.time), entities_(limits.entities) {}
    [[nodiscard]] static SpawnBudget unlimited() noexcept { return {}; }

    void count_entity() noexcept { entities_ -= entities_ > 0; }
    [[nodiscard]] bool spent() const noexcept { return entities_ == 0 || time_.spent(); }

private:
    SpawnBudget() noexcept = default;

    TimeBudget time_ = TimeBudget::unlimited();
    std::size_t entities_ = std::numeric_limits<std::size_t>::max();
};

class PICO_API SceneSpawner
{
public:
    SceneSpawner(World& world, SceneBlueprint blueprint, SceneId scene) noexcept;

    [[nodiscard]] Result<bool> advance(SceneModels& models, SpawnBudget& budget);
    [[nodiscard]] SceneRecorder take_recorder() noexcept { return SceneRecorder(std::move(recorded_)); }

private:
    [[nodiscard]] Result<> spawn_next(SceneModels& models);

    World* world_;
    SceneId scene_;
    SceneBlueprint blueprint_;
    std::vector<Entity> spawned_;
    std::vector<RecordedEntity> recorded_;
    detail::EntityLinker linker_;
    detail::PlacedPrefabLinker prefab_linker_;
};

struct SpawnOptions
{
    Entity parent;
    EntityIdentity identity = EntityIdentity::NEW;
    std::span<const entt::entity> handles;
    std::span<const BrokenEntityLink> broken_links;
};

[[nodiscard]] PICO_API Result<> check_mesh_renderers(const SceneBlueprint& blueprint, const SceneModels& models);
[[nodiscard]] PICO_API Result<Entity> spawn_blueprint(World& world, const SceneBlueprint& blueprint,
                                                      const SceneModels& models, const SpawnOptions& options = {});
[[nodiscard]] PICO_API Result<std::vector<Entity>> spawn_linked_blueprints(World& world,
                                                                           std::span<const SceneBlueprint> blueprints,
                                                                           std::span<const Entity> parents,
                                                                           const SceneModels& models);

}
