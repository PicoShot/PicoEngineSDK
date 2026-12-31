#pragma once

#include <pico/assets/detail/terrain_layer_load.hpp>
#include <pico/core/result.hpp>
#include <pico/jobs/job_handle.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/terrain/terrain_region_file.hpp>

#include <memory>
#include <utility>
#include <vector>

namespace pico
{
class AssetManager;
class ModelAssets;
}

namespace pico::detail
{

class TerrainRegionSource;

struct TerrainLoadServices
{
    MaterialStream& materials;
    ModelAssets& models;
};

class TerrainLoad
{
public:
    TerrainLoad(AssetManager& assets, const TerrainLoadServices& services, TerrainDocument document,
                TerrainPurpose purpose);
    ~TerrainLoad();

    TerrainLoad(const TerrainLoad&) = delete;
    TerrainLoad& operator=(const TerrainLoad&) = delete;

    [[nodiscard]] bool advance();
    [[nodiscard]] Result<TerrainRef> finish();
    [[nodiscard]] const std::shared_ptr<TerrainRegionSource>& source() const noexcept { return source_; }

private:
    struct LoadedRegion
    {
        TerrainRegionRecords records;
        std::vector<std::pair<TerrainTileId, TerrainTileRef>> tiles;
        std::vector<std::pair<UVec2, TerrainPlantListRef>> plants;
    };

    [[nodiscard]] static Result<LoadedRegion> read_region(const File& file, const TerrainShape& shape,
                                                          const UVec2& place, TerrainPurpose purpose);
    [[nodiscard]] Result<> collect_regions();
    void build_top_levels();

    AssetManager& assets_;
    TerrainDocument document_;
    TerrainLayerLoad layers_;
    std::vector<TerrainPlantKindAssets> plant_models_;
    TerrainPlants plants_;
    std::vector<JobFuture<Result<LoadedRegion>>> regions_;
    std::shared_ptr<TerrainRegionSource> source_;
    std::shared_ptr<TerrainTiles> tiles_;
    JobHandle building_;
    Result<> collected_;
};

}
