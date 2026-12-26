#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/prefab/prefab.hpp>
#include <pico/world/serialization/scene_content.hpp>

#include <map>
#include <memory>

namespace pico
{

class World;

class PICO_API PrefabSpawner
{
public:
    explicit PrefabSpawner(const SceneContentServices& services) : services_(services), content_(services) {}

    [[nodiscard]] Result<Entity> spawn(World& world, AssetId prefab, Entity parent);
    void update(World& world) { (void)content_.update(world); }
    void forget_loaded();
    void clear();

private:
    void request_assets(const std::shared_ptr<const Prefab>& prefab);

    SceneContentServices services_;
    SceneContent content_;
    std::map<AssetId, std::shared_ptr<const Prefab>> requested_;
};

}
