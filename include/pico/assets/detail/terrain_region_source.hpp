#pragma once

#include <pico/terrain/terrain_document.hpp>
#include <pico/terrain/terrain_region_file.hpp>
#include <pico/terrain/terrain_tile_source.hpp>

#include <array>

namespace pico
{
class AssetManager;
}

namespace pico::detail
{

struct TerrainRegion
{
    AssetId file;
    TerrainRegionRecords records;
};

class TerrainRegionSource final : public TerrainTileSource
{
public:
    TerrainRegionSource(AssetManager& assets, TerrainPurpose purpose) noexcept : assets_(assets), purpose_(purpose) {}

    void set_region(const UVec2& place, TerrainRegion region);

    [[nodiscard]] JobFuture<Result<TerrainTileRef>> load(const TerrainTileId& tile) override;

private:
    static constexpr std::size_t MAX_REGIONS = std::size_t{MAX_TERRAIN_REGIONS_PER_SIDE} * MAX_TERRAIN_REGIONS_PER_SIDE;

    [[nodiscard]] static std::size_t index_of(const UVec2& place) noexcept;

    AssetManager& assets_;
    TerrainPurpose purpose_;
    std::array<TerrainRegion, MAX_REGIONS> regions_;
};

}
