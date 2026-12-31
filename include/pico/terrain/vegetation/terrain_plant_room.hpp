#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/vegetation/terrain_plant_kind.hpp>
#include <pico/terrain/vegetation/terrain_plant_placement.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

class LoadedTerrain;

class TerrainPlantRoom
{
public:
    TerrainPlantRoom(const LoadedTerrain& terrain, const TerrainPlantKind& kind, const TerrainPlantArea& area);

    [[nodiscard]] bool is_free(const Vec2& position) const noexcept;
    void take(const Vec2& position) { add(position, spacing_); }

private:
    struct Neighbor
    {
        Vec2 position{0.0f};
        float distance_squared = 0.0f;
        std::int32_t next = -1;
    };

    void add(const Vec2& position, float distance);
    void add_plants(const LoadedTerrain& terrain, const UVec2& tile, std::span<const float> distances);
    [[nodiscard]] IVec2 cell_of(const Vec2& position) const noexcept;

    float spacing_;
    TerrainPlantArea area_;
    float cell_size_;
    IVec2 cells_{0};
    std::vector<std::int32_t> first_in_cell_;
    std::vector<Neighbor> neighbors_;
};

}
