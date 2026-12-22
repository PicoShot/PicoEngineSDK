#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/mesh/mesh.hpp>
#include <pico/graphics/model/model_part.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/world/components.hpp>
#include <pico/world/entity.hpp>

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class World;

struct ModelMaterial
{
    std::string name;
    ModelPartId id;
    MaterialRef material;
    AssetId replacement{};
    bool replacement_missing = false;
};

struct ModelPrimitive
{
    ModelPartId id;
    MeshRef mesh;
    MaterialRef material;
};

struct ModelMesh
{
    std::string name;
    ModelPartId id;
    std::vector<ModelPrimitive> primitives;
};

struct ModelNode
{
    std::string name;
    Transform local_transform;
    std::int32_t parent_index = -1;
    std::int32_t mesh_index = -1;
};

class PICO_API Model
{
public:
    Model(std::string name, Aabb bounds, std::vector<TextureRef> textures, std::vector<ModelMaterial> materials,
          std::vector<ModelMesh> meshes, std::vector<ModelNode> nodes) noexcept;

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    [[nodiscard]] std::string_view name() const noexcept { return name_; }
    [[nodiscard]] const Aabb& bounds() const noexcept { return bounds_; }
    [[nodiscard]] std::span<const TextureRef> textures() const noexcept { return textures_; }
    [[nodiscard]] std::span<const ModelMaterial> materials() const noexcept { return materials_; }
    [[nodiscard]] std::span<const ModelMesh> meshes() const noexcept { return meshes_; }
    [[nodiscard]] std::span<const ModelNode> nodes() const noexcept { return nodes_; }

private:
    std::string name_;
    Aabb bounds_;
    std::vector<TextureRef> textures_;
    std::vector<ModelMaterial> materials_;
    std::vector<ModelMesh> meshes_;
    std::vector<ModelNode> nodes_;
};

using ModelRef = std::shared_ptr<const Model>;

[[nodiscard]] PICO_API Mat4 model_space_matrix(std::span<const ModelNode> nodes, std::size_t node);
PICO_API void add_model_parts(Entity root, const Model& model);
[[nodiscard]] PICO_API Entity instantiate_model(World& world, const Model& model, std::string_view root_name = {},
                                                Entity parent = {});

}
