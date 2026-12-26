#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/mesh/builtin_shapes.hpp>
#include <pico/graphics/model/model.hpp>
#include <pico/world/components/rendering/mesh_renderer.hpp>
#include <pico/world/serialization/asset_identity_map.hpp>
#include <pico/world/serialization/mesh_renderer_reference.hpp>

#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <variant>
#include <vector>

namespace pico
{

class MaterialLibrary;
class MeshLibrary;

enum class StandInReason : std::uint8_t
{
    LOADING,
    MISSING,
};

class PICO_API SceneModels
{
public:
    [[nodiscard]] Result<> bind(AssetId id, const Model& model);
    void begin_loading(AssetId id);
    void fail_loading(AssetId id);
    void bind_builtins(MeshLibrary& meshes, MaterialLibrary& materials);
    void bind_builtin(BuiltinMesh shape, MeshRef mesh, MaterialRef default_material = {});
    void bind_material_asset(AssetId id, MaterialRef material);

    [[nodiscard]] Result<> prepare(std::span<const MeshRendererReference> references);
    void bind_stand_in_mesh(const ModelMeshReference& reference, StandInReason reason, MeshRef mesh,
                            MaterialRef material);
    void bind_stand_in_material(const MaterialReference& reference, StandInReason reason, MaterialRef material);

    [[nodiscard]] Result<MeshRendererReference> identify(const MeshRenderer& renderer) const;
    [[nodiscard]] Result<MeshRenderer> resolve(const MeshRendererReference& reference) const;

    [[nodiscard]] MaterialRef find_material_asset(AssetId id) const noexcept;
    [[nodiscard]] std::optional<AssetId> identify_material(const MaterialRef& material) const;
    [[nodiscard]] std::vector<MaterialRef> drawn_materials() const;
    [[nodiscard]] Result<MaterialRef> own_material(const MeshRef& mesh) const;
    [[nodiscard]] bool is_missing(const MeshReference& mesh) const;
    [[nodiscard]] bool is_missing(const MaterialReference& material) const;
    [[nodiscard]] std::set<AssetId> missing_assets() const;

private:
    struct ModelMeshBinding
    {
        MeshRef mesh;
        MaterialRef own_material;
        bool is_stand_in = false;
    };

    struct ModelMeshIdentity
    {
        ModelMeshReference reference;
        std::weak_ptr<Material> own_material;
    };

    void unbind_model(AssetId id);
    [[nodiscard]] StandInReason stand_in_reason(AssetId model) const;
    [[nodiscard]] Result<> prepare_mesh(const ModelMeshReference& reference);
    [[nodiscard]] Result<> prepare_material(const MaterialReference& reference);
    [[nodiscard]] const ModelMeshBinding* find_model_mesh(const ModelMeshReference& reference) const;
    [[nodiscard]] std::optional<BuiltinMesh> identify_builtin(const MeshRef& mesh) const noexcept;
    [[nodiscard]] Result<MeshReference> identify_mesh(const MeshRef& mesh) const;
    [[nodiscard]] Result<MeshRenderer> resolve_mesh(const MeshReference& reference) const;
    [[nodiscard]] Result<MaterialRef> resolve_material(const MaterialReference& reference,
                                                       const MaterialRef& own_material) const;
    [[nodiscard]] Result<MaterialRef> engine_default_material() const;

    std::map<ModelMeshReference, ModelMeshBinding> model_meshes_;
    std::map<ModelMaterialReference, MaterialRef> model_materials_;
    std::map<AssetId, MaterialRef> material_assets_;
    std::array<MeshRef, BUILTIN_MESH_COUNT> builtin_meshes_{};
    std::array<MaterialRef, BUILTIN_MESH_COUNT> builtin_materials_{};
    detail::AssetIdentityMap<const Mesh, ModelMeshIdentity> mesh_identities_;
    detail::AssetIdentityMap<Material, MaterialReference> material_identities_;
    std::set<MeshReference> missing_meshes_;
    std::set<MaterialReference> missing_materials_;
    std::set<AssetId> loading_models_;
    MeshLibrary* meshes_ = nullptr;
    MaterialLibrary* materials_ = nullptr;
};

}
