#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/graphics/mesh/builtin_shapes.hpp>
#include <pico/graphics/model/model_part.hpp>

#include <compare>
#include <variant>

namespace pico
{

struct ModelMeshReference
{
    AssetId model;
    ModelPartId mesh;
    ModelPartId primitive;
    auto operator<=>(const ModelMeshReference&) const = default;
};

struct ModelMaterialReference
{
    AssetId model;
    ModelPartId material;
    auto operator<=>(const ModelMaterialReference&) const = default;
};

struct NoMesh
{
    auto operator<=>(const NoMesh&) const = default;
};

struct MeshOwnMaterial
{
    auto operator<=>(const MeshOwnMaterial&) const = default;
};

struct EngineDefaultMaterial
{
    auto operator<=>(const EngineDefaultMaterial&) const = default;
};

using MeshReference = std::variant<NoMesh, BuiltinMesh, ModelMeshReference>;
using MaterialReference = std::variant<MeshOwnMaterial, EngineDefaultMaterial, AssetId, ModelMaterialReference>;

struct MeshRendererReference
{
    MeshReference mesh;
    MaterialReference material;
    auto operator<=>(const MeshRendererReference&) const = default;
};

}
