#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/model/model.hpp>
#include <pico/graphics/model/model_asset.hpp>
#include <pico/graphics/model/model_upload.hpp>

#include <memory>
#include <optional>
#include <string_view>

namespace pico
{

class FileSystem;
class MaterialLibrary;
class MeshLibrary;
class Renderer;
class TextureLibrary;

class PICO_API ModelLibrary
{
public:
    ~ModelLibrary();

    ModelLibrary(const ModelLibrary&) = delete;
    ModelLibrary& operator=(const ModelLibrary&) = delete;

    [[nodiscard]] Result<ModelRef> load(std::string_view path);
    [[nodiscard]] Result<ModelRef> create(std::string_view name, const ModelAsset& asset,
                                          std::optional<AssetKey> file = {});
    [[nodiscard]] ModelUpload begin_upload(std::string_view name, std::shared_ptr<const ModelAsset> asset,
                                           ModelMaterialResolver resolve_replacement = {},
                                           std::optional<AssetKey> file = {});
    [[nodiscard]] TextureLibrary& textures() noexcept;

private:
    friend class Renderer;
    struct Impl;

    ModelLibrary(const FileSystem& files, TextureLibrary& textures, MaterialLibrary& materials, MeshLibrary& meshes);

    std::unique_ptr<Impl> impl_;
};

}
