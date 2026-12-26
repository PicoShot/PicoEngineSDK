#pragma once

#include <pico/assets/asset_manager.hpp>
#include <pico/assets/asset_ref.hpp>
#include <pico/core/api.hpp>
#include <pico/game/prefab_spawner.hpp>
#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace pico
{

class ModelAssets;
class ModelSlot;
class World;

struct EntitySpawnOptions
{
    std::string_view name;
    Entity parent;
};

class PICO_API Spawner
{
public:
    Spawner(World& world, const AssetManager& assets, const SceneContentServices& services)
        : world_(world), assets_(assets), models_(services.models), prefabs_(services)
    {
    }

    Spawner(const Spawner&) = delete;
    Spawner& operator=(const Spawner&) = delete;

    Entity spawn(const AssetKey& asset, const Vec3& position, const std::optional<Quat>& rotation,
                 const EntitySpawnOptions& options);
    void add_loaded_models();
    void forget_loaded();
    void clear();

private:
    struct WaitingModel
    {
        Entity root;
        std::shared_ptr<const ModelSlot> model;
    };

    [[nodiscard]] Entity spawn_prefab(const AssetEntry& prefab, const EntitySpawnOptions& options);
    [[nodiscard]] Entity spawn_model(const AssetKey& model, const EntitySpawnOptions& options);
    [[nodiscard]] Entity create_root(const EntitySpawnOptions& options);
    [[nodiscard]] static bool finish(const WaitingModel& waiting);
    void keep_loaded(const std::shared_ptr<const ModelSlot>& model);

    World& world_;
    const AssetManager& assets_;
    ModelAssets* models_;
    PrefabSpawner prefabs_;
    std::vector<WaitingModel> waiting_;
    std::vector<std::shared_ptr<const ModelSlot>> kept_models_;
};

}
