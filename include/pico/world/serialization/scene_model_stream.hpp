#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/assets/model_assets.hpp>

#include <cstddef>
#include <cstdint>
#include <map>

namespace pico
{

class SceneModels;
class World;

class PICO_API SceneModelStream
{
public:
    const ModelHandle& track(AssetId id, ModelAssets& assets, SceneModels& models);
    [[nodiscard]] bool update(World& world, SceneModels& models);
    [[nodiscard]] std::size_t loading_count() const;

private:
    struct TrackedModel
    {
        ModelHandle handle;
        std::uint64_t bound_revision = 0;
    };

    static void bind_current(AssetId id, TrackedModel& tracked, SceneModels& models);

    std::map<AssetId, TrackedModel> tracked_;
};

[[nodiscard]] PICO_API Result<> relink_mesh_renderers(World& world, SceneModels& models);

}
