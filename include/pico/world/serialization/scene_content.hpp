#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/serialization/scene_model_stream.hpp>
#include <pico/world/serialization/scene_models.hpp>

#include <cstddef>
#include <map>
#include <memory>
#include <set>

namespace pico
{

class MaterialAssets;
class MaterialLibrary;
class MaterialPipelines;
class MaterialSlot;
class MaterialStream;
class MeshLibrary;
class ModelAssets;
class PrefabSource;
class TerrainAssets;
class LoadedTerrain;
class World;
struct SceneAssets;
struct SceneBlueprint;

struct SceneContentServices
{
    ModelAssets* models = nullptr;
    MaterialAssets* materials = nullptr;
    MaterialStream* material_stream = nullptr;
    MeshLibrary* mesh_library = nullptr;
    MaterialLibrary* material_library = nullptr;
    MaterialPipelines* pipelines = nullptr;
    PrefabSource* prefabs = nullptr;
    TerrainAssets* terrains = nullptr;
};

class PICO_API SceneContent
{
public:
    SceneContent() = default;
    explicit SceneContent(const SceneContentServices& services);

    void request(const SceneAssets& assets, AssetId scene);
    void stream(const SceneAssets& assets, AssetId scene);
    [[nodiscard]] Result<> spawn(World& world, const SceneBlueprint& blueprint);
    [[nodiscard]] Result<Entity> spawn_prefab(World& world, const SceneBlueprint& blueprint);
    bool bind_loaded();
    [[nodiscard]] bool update(World& world);

    [[nodiscard]] Result<ModelHandle> track_model(AssetId id);
    [[nodiscard]] std::size_t loading_count() const;
    [[nodiscard]] bool prepare_pipelines() const;
    [[nodiscard]] SceneModels& models() noexcept { return models_; }
    [[nodiscard]] const SceneModels& models() const noexcept { return models_; }

private:
    void request_models(const std::set<AssetId>& models);
    void load_materials(const std::set<AssetId>& materials, AssetId scene);
    void request_terrains(const std::set<AssetId>& terrains);
    void stream_materials(const std::set<AssetId>& materials, AssetId scene);

    SceneContentServices services_;
    SceneModels models_;
    SceneModelStream stream_;
    std::map<AssetId, std::shared_ptr<const MaterialSlot>> streamed_materials_;
    std::map<AssetId, std::shared_ptr<LoadedTerrain>> terrains_;
};

}
