#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/core/time_budget.hpp>
#include <pico/graphics/model/model.hpp>
#include <pico/graphics/texture/texture_upload.hpp>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

struct ModelAsset;
struct ModelMaterialAsset;
struct ModelMeshAsset;
class MaterialLibrary;
class MeshLibrary;
class TextureLibrary;

using ModelMaterialResolver = std::function<Result<MaterialRef>(AssetId)>;

class PICO_API ModelUpload
{
public:
    ModelUpload(std::string name, std::shared_ptr<const ModelAsset> asset, TextureLibrary& textures,
                MaterialLibrary& materials, MeshLibrary& meshes, ModelMaterialResolver resolve_replacement = {},
                std::optional<AssetKey> file = {});

    [[nodiscard]] Result<ModelRef> advance(std::uint64_t byte_budget, const TimeBudget& time = TimeBudget::unlimited());
    [[nodiscard]] std::uint64_t last_advance_bytes() const noexcept { return last_advance_bytes_; }
    [[nodiscard]] std::size_t uploaded_textures() const noexcept { return textures_.size(); }

private:
    [[nodiscard]] bool finished() const noexcept;
    [[nodiscard]] Result<std::uint64_t> upload_next(std::uint64_t byte_budget);
    [[nodiscard]] Result<std::uint64_t> upload_texture(std::uint64_t byte_budget);
    [[nodiscard]] std::optional<TextureSource> texture_source(const TextureLayout& layout) const;
    [[nodiscard]] Result<std::uint64_t> create_material();
    [[nodiscard]] Result<std::uint64_t> upload_primitive();
    [[nodiscard]] Result<MaterialRef> resolve_replacement(AssetId material) const;
    void begin_mesh();
    void finish_empty_meshes();
    [[nodiscard]] Result<MaterialRef> primitive_material(std::int32_t material_index);
    [[nodiscard]] ModelRef assemble();

    std::string name_;
    std::shared_ptr<const ModelAsset> asset_;
    TextureLibrary& texture_library_;
    MaterialLibrary& material_library_;
    MeshLibrary& mesh_library_;
    ModelMaterialResolver resolve_replacement_;
    std::optional<AssetKey> file_;
    std::optional<TextureUpload> texture_upload_;
    std::vector<TextureRef> textures_;
    std::vector<ModelMaterial> materials_;
    std::vector<ModelMesh> meshes_;
    std::vector<ModelPartId> mesh_primitive_ids_;
    MaterialRef default_material_;
    std::uint64_t last_advance_bytes_ = 0;
};

}
