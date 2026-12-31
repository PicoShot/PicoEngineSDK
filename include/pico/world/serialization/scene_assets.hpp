#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/world/serialization/mesh_renderer_reference.hpp>

#include <set>
#include <span>

namespace pico
{

class PrefabSource;
struct SceneBlueprint;

struct SceneAssets
{
    std::set<AssetId> models;
    std::set<AssetId> materials;
    std::set<AssetId> prefabs;
    std::set<AssetId> terrains;

    void add(const SceneAssets& other);
};

[[nodiscard]] PICO_API SceneAssets find_mesh_assets(std::span<const MeshRendererReference> mesh_renderers);
[[nodiscard]] PICO_API SceneAssets find_field_assets(const SceneBlueprint& blueprint, PrefabSource* prefabs);
[[nodiscard]] PICO_API SceneAssets find_scene_assets(const SceneBlueprint& blueprint, PrefabSource* prefabs);

}
