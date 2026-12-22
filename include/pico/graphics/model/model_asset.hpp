#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/mesh/mesh.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/graphics/model/model_part.hpp>
#include <pico/graphics/texture/texture_asset.hpp>
#include <pico/graphics/texture_format.hpp>
#include <pico/math/types.hpp>
#include <pico/world/components.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace pico
{

enum class ModelShaderType : std::uint8_t
{
    PBR = 0,
    UNLIT = 1,
};

struct ModelTextureAsset
{
    std::string name;
    ModelPartId id{};
    TextureAsset image;
    SamplerType sampler = SamplerType::LINEAR_WRAP;
};

struct ModelMaterialAsset
{
    std::string name;
    ModelPartId id{};
    AssetId replacement{};
    ModelShaderType shader = ModelShaderType::PBR;
    AlphaMode alpha_mode = AlphaMode::OPAQUE;
    bool double_sided = false;

    Vec4 base_color{1.0f, 1.0f, 1.0f, 1.0f};
    float metallic = 1.0f;
    float roughness = 1.0f;
    float normal_scale = 1.0f;
    float occlusion_strength = 1.0f;
    Vec3 emissive{0.0f, 0.0f, 0.0f};
    float alpha_cutoff = 0.5f;
    Vec2 uv_scale{1.0f, 1.0f};

    std::int32_t base_color_texture = -1;
    std::int32_t metallic_roughness_texture = -1;
    std::int32_t normal_texture = -1;
    std::int32_t occlusion_texture = -1;
    std::int32_t emissive_texture = -1;
    SamplerType sampler = SamplerType::LINEAR_WRAP;
};

struct ModelPrimitiveAsset
{
    MeshData data;
    Aabb bounds;
    std::int32_t material_index = -1;
};

struct ModelMeshAsset
{
    std::string name;
    ModelPartId id{};
    std::vector<ModelPrimitiveAsset> primitives;
};

struct ModelNodeAsset
{
    std::string name;
    Transform local_transform;
    std::int32_t parent_index = -1;
    std::int32_t mesh_index = -1;
};

struct ModelAsset
{
    Aabb bounds;
    std::vector<ModelTextureAsset> textures;
    std::vector<ModelMaterialAsset> materials;
    std::vector<ModelMeshAsset> meshes;
    std::vector<ModelNodeAsset> nodes;

    [[nodiscard]] PICO_API const ModelMeshAsset* find_mesh(ModelPartId id) const noexcept;
    [[nodiscard]] PICO_API const ModelMaterialAsset* find_material(ModelPartId id) const noexcept;
    [[nodiscard]] PICO_API const ModelTextureAsset* find_texture(ModelPartId id) const noexcept;
    [[nodiscard]] PICO_API std::vector<ModelPartId> primitive_ids(const ModelMeshAsset& mesh) const;
};

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const ModelAsset& asset);
[[nodiscard]] PICO_API Result<ModelAsset> deserialize_model_asset(std::span<const std::byte> data);

}
