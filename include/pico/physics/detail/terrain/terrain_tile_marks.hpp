#pragma once

#include <pico/terrain/terrain_shape.hpp>

#include <bitset>
#include <cstddef>

namespace pico::detail
{

class TerrainTileMarks
{
public:
    void mark_around(const TerrainShape& shape, const Vec3& position, float reach) noexcept;
    void mark_all(const TerrainShape& shape) noexcept;
    void clear() noexcept { marked_.reset(); }

    [[nodiscard]] bool contains(const TerrainTileId& tile) const noexcept { return marked_[index_of(tile)]; }
    template <class Visit> void for_each(const TerrainShape& shape, const Visit& visit) const
    {
        for (std::uint32_t z = 0; z < shape.tiles.y; ++z)
        {
            for (std::uint32_t x = 0; x < shape.tiles.x; ++x)
            {
                if (const TerrainTileId tile{.x = x, .z = z}; contains(tile))
                {
                    visit(tile);
                }
            }
        }
    }

private:
    [[nodiscard]] static constexpr std::size_t index_of(const TerrainTileId& tile) noexcept
    {
        return std::size_t{tile.z} * MAX_TERRAIN_TILES_PER_SIDE + tile.x;
    }

    std::bitset<std::size_t{MAX_TERRAIN_TILES_PER_SIDE} * MAX_TERRAIN_TILES_PER_SIDE> marked_;
};

}
