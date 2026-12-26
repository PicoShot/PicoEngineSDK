#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <memory>
#include <set>
#include <string>

namespace pico
{

struct Prefab
{
    SceneBlueprint blueprint;
    std::set<AssetId> uses;
    std::string json;

    [[nodiscard]] AssetId id() const noexcept { return blueprint.id; }
    [[nodiscard]] EntityId root_source() const noexcept { return blueprint.nodes.front().id; }
    [[nodiscard]] EntityId id_in_copy(EntityId copy, EntityId source) const noexcept
    {
        return source == root_source() ? copy : EntityId::derive(copy, source);
    }
};

class PrefabSource
{
public:
    virtual ~PrefabSource() = default;

    [[nodiscard]] virtual std::shared_ptr<const Prefab> find(AssetId prefab) = 0;
};

}
