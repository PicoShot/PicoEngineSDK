#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/terrain_document.hpp>
#include <pico/terrain/terrain_ground.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>
#include <pico/terrain/terrain_tile.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

class TerrainRules
{
public:
    TerrainRules() = default;
    PICO_API explicit TerrainRules(std::span<const TerrainLayer> layers);

    [[nodiscard]] bool has_automatic_layers() const noexcept { return !layers_.empty(); }
    [[nodiscard]] PICO_API TerrainGround ground_at(const TerrainSurfacePoint& point) const noexcept;

    bool operator==(const TerrainRules&) const = default;

private:
    struct AutomaticLayer
    {
        std::uint32_t slot = 0;
        TerrainPlaceRule rule;

        bool operator==(const AutomaticLayer&) const = default;
    };

    std::uint32_t base_slot_ = 0;
    std::vector<AutomaticLayer> layers_;
    bool uses_angles_ = false;
};

struct TerrainTilePlace
{
    const TerrainShape& shape;
    TerrainTileId id;
};

[[nodiscard]] TerrainSurfacePoint terrain_surface_point(const TerrainTile& tile, const TerrainTilePlace& place,
                                                        const IVec2& sample) noexcept;
void paint_automatically(const TerrainRules& rules, const TerrainTile& tile, const TerrainTilePlace& place,
                         const TerrainSampleRect& area, std::span<TerrainGround> ground);

}
