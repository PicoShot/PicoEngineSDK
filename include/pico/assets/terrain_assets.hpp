#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/terrain/terrain_region_file.hpp>
#include <pico/terrain/terrain_source.hpp>

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace pico
{

class AssetManager;
class FileSystem;
class MaterialStream;
class ModelAssets;

namespace detail
{
class TerrainLayerLoad;
class TerrainLoad;
class TerrainRegionSource;
}

class PICO_API TerrainAssets final : public TerrainSource
{
public:
    TerrainAssets(FileSystem& files, AssetManager& assets, MaterialStream& materials, ModelAssets& models,
                  TerrainPurpose purpose = TerrainPurpose::PLAY) noexcept;
    ~TerrainAssets() override;

    TerrainAssets(const TerrainAssets&) = delete;
    TerrainAssets& operator=(const TerrainAssets&) = delete;

    [[nodiscard]] TerrainRef find(AssetId terrain) override;
    [[nodiscard]] bool is_loading(AssetId terrain) const;

    void change_layers(AssetId terrain, std::vector<TerrainLayer> layers);
    void change_plant_kinds(AssetId terrain, std::vector<TerrainPlantKind> kinds);

    [[nodiscard]] std::vector<AssetId> unsaved_terrains() const;
    [[nodiscard]] Result<> save(AssetId terrain);
    void discard_changes(AssetId terrain);

private:
    using WriteTimes = std::vector<std::optional<std::filesystem::file_time_type>>;

    struct Entry
    {
        std::unique_ptr<detail::TerrainLoad> loading;
        std::unique_ptr<detail::TerrainLayerLoad> loading_layers;
        std::weak_ptr<LoadedTerrain> loaded;
        TerrainRef unsaved;
        std::weak_ptr<detail::TerrainRegionSource> source;
        std::vector<AssetId> files;
        WriteTimes written;
        std::uint64_t catalog_revision = 0;
        bool is_outdated = false;
        bool has_failed = false;
    };

    [[nodiscard]] WriteTimes write_times(const std::vector<AssetId>& files) const;
    void follow_files(Entry& entry) const;
    [[nodiscard]] Result<> start_loading(AssetId terrain, Entry& entry);
    [[nodiscard]] Result<> save_regions(Entry& entry, const LoadedTerrain& terrain);
    void update_layers(Entry& entry, LoadedTerrain& terrain) const;
    [[nodiscard]] TerrainRef finish_loading(AssetId terrain, Entry& entry);

    FileSystem& files_;
    AssetManager& assets_;
    MaterialStream& materials_;
    ModelAssets& models_;
    TerrainPurpose purpose_;
    std::map<AssetId, Entry> entries_;
};

}
