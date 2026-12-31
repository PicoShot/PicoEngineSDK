#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/terrain/terrain_tile.hpp>
#include <pico/terrain/vegetation/terrain_plant_list.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace pico
{

class File;

inline constexpr std::string_view TERRAIN_REGION_EXTENSION = ".pregion";

struct TerrainTileBlock
{
    TerrainTileInfo info;
    std::vector<std::byte> bytes;
    std::vector<std::byte> under_paths;

    [[nodiscard]] std::size_t byte_count() const noexcept { return bytes.size() + under_paths.size(); }
};

struct TerrainPlantBlock
{
    std::uint32_t count = 0;
    std::uint32_t count_under_paths = 0;
    std::vector<std::byte> bytes;
    std::vector<std::byte> under_paths;

    [[nodiscard]] std::size_t byte_count() const noexcept { return bytes.size() + under_paths.size(); }
};

enum class TerrainPurpose : std::uint8_t
{
    PLAY,
    EDIT,
};

struct TerrainTileRecord
{
    TerrainTileInfo info;
    std::uint64_t offset = 0;
    std::uint32_t size = 0;
    std::uint32_t under_paths_size = 0;

    [[nodiscard]] bool exists() const noexcept { return size > 0; }
};

struct TerrainPlantRecord
{
    std::uint64_t offset = 0;
    std::uint32_t size = 0;
    std::uint32_t count = 0;
    std::uint32_t size_under_paths = 0;
    std::uint32_t count_under_paths = 0;
};

inline constexpr std::uint32_t TERRAIN_REGION_PLANT_LISTS =
    TERRAIN_REGION_TILES_PER_SIDE * TERRAIN_REGION_TILES_PER_SIDE;

struct TerrainRegionBlocks
{
    std::array<TerrainTileBlock, TERRAIN_REGION_TILES> tiles;
    std::array<TerrainPlantBlock, TERRAIN_REGION_PLANT_LISTS> plants;
};

struct TerrainRegionRecords
{
    std::array<TerrainTileRecord, TERRAIN_REGION_TILES> tiles;
    std::array<TerrainPlantRecord, TERRAIN_REGION_PLANT_LISTS> plants;
};

[[nodiscard]] PICO_API TerrainTileBlock compress_terrain_tile(const TerrainTile& tile);
[[nodiscard]] PICO_API Result<TerrainTileRef> decompress_terrain_tile(const TerrainTileBlock& block,
                                                                      std::uint32_t level);
[[nodiscard]] PICO_API TerrainPlantBlock compress_terrain_plants(const TerrainPlantListRef& plants);
[[nodiscard]] PICO_API Result<TerrainPlantListRef> decompress_terrain_plants(const TerrainPlantBlock& block);
[[nodiscard]] PICO_API std::vector<std::byte> serialize_terrain_region(const TerrainRegionBlocks& blocks);

[[nodiscard]] PICO_API Result<TerrainRegionRecords> read_terrain_region_records(const File& file);
[[nodiscard]] PICO_API Result<TerrainTileBlock> read_terrain_tile_block(const File& file,
                                                                        const TerrainTileRecord& record,
                                                                        TerrainPurpose purpose);
[[nodiscard]] PICO_API Result<TerrainTileRef> read_terrain_tile(const File& file, const TerrainTileRecord& record,
                                                                std::uint32_t slot, TerrainPurpose purpose);
[[nodiscard]] PICO_API Result<TerrainPlantListRef> read_terrain_plants(const File& file,
                                                                       const TerrainPlantRecord& record,
                                                                       TerrainPurpose purpose);

}
