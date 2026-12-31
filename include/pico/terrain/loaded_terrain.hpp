#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/terrain/detail/terrain_tile_stream.hpp>
#include <pico/terrain/terrain_document.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>
#include <pico/terrain/terrain_tile_source.hpp>
#include <pico/terrain/terrain_tiles.hpp>
#include <pico/terrain/vegetation/terrain_plants.hpp>

#include <cstdint>
#include <memory>
#include <set>
#include <span>
#include <vector>

namespace pico
{

class JobSystem;

struct TerrainLayerAssets
{
    MaterialRef material;
    TextureRef height_map;
};

struct TerrainContent
{
    TerrainDocument document;
    TerrainTiles tiles;
    std::vector<TerrainLayerAssets> layer_assets;
    TerrainPlants plants;
    std::vector<TerrainPlantKindAssets> plant_kind_assets;
    std::shared_ptr<TerrainTileSource> source;
};

struct TerrainTileChange
{
    TerrainTileId id;
    TerrainTileRef tile;
};

struct TerrainPlantChange
{
    UVec2 tile{0};
    TerrainPlantListRef plants;
};

enum class TerrainChangeKind : std::uint8_t
{
    PERMANENT,
    TEMPORARY,
};

struct TerrainUnsavedChanges
{
    std::set<TerrainTileId> tiles;
    std::set<TerrainTileId> plants;
    bool document = false;

    [[nodiscard]] bool empty() const noexcept { return !document && tiles.empty() && plants.empty(); }
};

class PICO_API LoadedTerrain
{
public:
    explicit LoadedTerrain(TerrainContent content);
    ~LoadedTerrain();

    LoadedTerrain(const LoadedTerrain&) = delete;
    LoadedTerrain& operator=(const LoadedTerrain&) = delete;

    [[nodiscard]] const TerrainDocument& document() const noexcept { return document_; }
    [[nodiscard]] const TerrainShape& shape() const noexcept { return tiles_.shape(); }
    [[nodiscard]] const TerrainTiles& tiles() const noexcept { return tiles_; }
    [[nodiscard]] std::span<const TerrainLayer> layers() const noexcept { return document_.layers; }
    [[nodiscard]] std::span<const TerrainLayerAssets> layer_assets() const noexcept { return layer_assets_; }
    [[nodiscard]] const TerrainPlants& plants() const noexcept { return plants_; }
    [[nodiscard]] std::span<const TerrainPlantKind> plant_kinds() const noexcept { return document_.plant_kinds; }
    [[nodiscard]] std::span<const TerrainPlantKindAssets> plant_kind_assets() const noexcept
    {
        return plant_kind_assets_;
    }
    [[nodiscard]] std::uint64_t tiles_revision() const noexcept { return tiles_revision_; }
    [[nodiscard]] std::uint64_t paths_revision() const noexcept { return paths_revision_; }

    void set_layers(std::vector<TerrainLayer> layers, std::vector<TerrainLayerAssets> assets);
    void set_paths(std::vector<TerrainPath> paths);
    void set_layer_assets(std::vector<TerrainLayerAssets> assets);
    void set_plant_kinds(std::vector<TerrainPlantKind> kinds, std::vector<TerrainPlantKindAssets> assets);
    void set_plant_kind_assets(std::vector<TerrainPlantKindAssets> assets);

    void request_children(const TerrainTileId& parent, float importance);
    void update_streaming(std::uint64_t frame);
    void load_now(const TerrainTileId& tile);
    [[nodiscard]] bool load_samples(std::uint32_t level, const TerrainSampleRect& samples);
    [[nodiscard]] bool load_samples_around(const TerrainSampleRect& changed);
    void finish_loading();
    void retry_failed_tiles() { stream_.retry_failed(); }

    bool change_tiles(std::span<const TerrainTileChange> changes, const TerrainSampleRect& changed, JobSystem& jobs,
                      TerrainChangeKind kind = TerrainChangeKind::PERMANENT);
    void change_plants(std::span<const TerrainPlantChange> changes,
                       TerrainChangeKind kind = TerrainChangeKind::PERMANENT);
    void forget_temporary_changes();
    [[nodiscard]] const TerrainUnsavedChanges& unsaved_changes() const noexcept { return unsaved_; }
    void set_unsaved_changes(TerrainUnsavedChanges unsaved);
    void mark_saved() { set_unsaved_changes({}); }

private:
    [[nodiscard]] bool load_changed_levels(const TerrainSampleRect& changed);
    void refresh_coarse_levels(const TerrainSampleRect& changed, JobSystem& jobs, TerrainChangeKind kind);
    void keep_change(const TerrainTileId& id, TerrainTileRef tile, TerrainChangeKind kind);
    void keep_changed_tiles_loaded();
    void keep_plants(const UVec2& tile, TerrainPlantListRef plants, TerrainChangeKind kind);
    void move_plants_with_ground(std::span<const TerrainTileChange> changes, TerrainChangeKind kind);

    TerrainDocument document_;
    TerrainTiles tiles_;
    std::vector<TerrainLayerAssets> layer_assets_;
    TerrainPlants plants_;
    std::vector<TerrainPlantKindAssets> plant_kind_assets_;
    detail::TerrainTileStream stream_;
    TerrainUnsavedChanges unsaved_;
    std::set<TerrainTileId> temporary_tiles_;
    std::uint64_t tiles_revision_ = 0;
    std::uint64_t paths_revision_ = 0;
};

using TerrainRef = std::shared_ptr<LoadedTerrain>;

[[nodiscard]] PICO_API TerrainRef create_terrain(TerrainTiles tiles, std::vector<TerrainLayer> layers,
                                                 std::vector<TerrainLayerAssets> layer_assets);

}
