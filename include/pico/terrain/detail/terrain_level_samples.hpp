#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <cstdint>

namespace pico::detail
{

class TerrainLevelSamples
{
public:
    TerrainLevelSamples(const TerrainTiles& tiles, std::uint32_t level) noexcept;

    [[nodiscard]] std::uint16_t height(std::int32_t x, std::int32_t z) const;
    [[nodiscard]] std::uint16_t height_under_paths(std::int32_t x, std::int32_t z) const;
    [[nodiscard]] TerrainGround ground(std::int32_t x, std::int32_t z) const;
    [[nodiscard]] Vec3 normal(std::int32_t x, std::int32_t z) const;

private:
    struct Place
    {
        const TerrainTile& tile;
        std::uint32_t x = 0;
        std::uint32_t z = 0;
    };

    [[nodiscard]] Place place(std::int32_t x, std::int32_t z) const;

    const TerrainTiles& tiles_;
    std::uint32_t level_ = 0;
    UVec2 tile_count_;
    IVec2 last_sample_;
    float slope_scale_ = 1.0f;
};

}
