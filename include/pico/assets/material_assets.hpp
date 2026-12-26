#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_reference.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material_document.hpp>
#include <pico/graphics/material/material_reference_resolver.hpp>

#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

class AssetManager;
class FileSystem;
class MaterialLibrary;
class TextureLibrary;

class PICO_API MaterialAssets final : private MaterialReferenceResolver
{
public:
    MaterialAssets(FileSystem& files, const AssetManager& assets, MaterialLibrary& materials,
                   TextureLibrary& textures) noexcept
        : files_(files), assets_(assets), materials_(materials), textures_(textures)
    {
    }

    MaterialAssets(const MaterialAssets&) = delete;
    MaterialAssets& operator=(const MaterialAssets&) = delete;

    [[nodiscard]] Result<MaterialRef> load(const AssetReference& material);
    [[nodiscard]] const MaterialDocument* find_document(const AssetReference& material) const;
    [[nodiscard]] Result<> update(const AssetReference& material, MaterialDocument document);
    [[nodiscard]] Result<> save(const AssetReference& material);

private:
    struct UnsavedEdit
    {
        MaterialDocument saved;
        MaterialRef material;
    };

    struct LoadedMaterial
    {
        MaterialDocument document;
        std::weak_ptr<Material> material;
        std::optional<UnsavedEdit> unsaved;
    };

    static constexpr std::size_t FIRST_SWEEP = 64;

    [[nodiscard]] Result<MaterialRef> load_file(AssetId id, const std::string& virtual_path);
    [[nodiscard]] LoadedMaterial* find_loaded(AssetId id);
    [[nodiscard]] const LoadedMaterial* find_loaded(AssetId id) const;
    void sweep_unused();
    [[nodiscard]] Result<> rebind_source(AssetId id, Material& material, const MaterialDocument& document);

    [[nodiscard]] Result<std::string> resolve_shader(const AssetReference& shader) override;
    [[nodiscard]] Result<TextureRef> resolve_texture(const AssetReference& texture) override;
    [[nodiscard]] Result<MaterialRef> resolve_material(const AssetReference& material) override;

    FileSystem& files_;
    const AssetManager& assets_;
    MaterialLibrary& materials_;
    TextureLibrary& textures_;
    std::map<AssetId, LoadedMaterial> loaded_;
    std::vector<AssetId> loading_;
    std::size_t next_sweep_ = FIRST_SWEEP;
};

}
