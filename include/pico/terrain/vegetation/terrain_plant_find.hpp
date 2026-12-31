#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/vegetation/terrain_plant.hpp>

#include <cstdint>
#include <optional>
#include <vector>

namespace pico
{

class LoadedTerrain;
struct TerrainShape;

struct FoundTerrainPlant
{
    UVec2 tile{0};
    TerrainPlant plant;
};

struct TerrainPlantSearch
{
    Vec2 center{0.0f};
    float radius = 1.0f;
    std::optional<std::uint32_t> kind;

    [[nodiscard]] PICO_API bool matches(const TerrainShape& shape, const FoundTerrainPlant& found) const noexcept;
};

[[nodiscard]] PICO_API std::vector<FoundTerrainPlant> find_terrain_plants(const LoadedTerrain& terrain,
                                                                          const TerrainPlantSearch& search);

}
