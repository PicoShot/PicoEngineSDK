#pragma once

#include <pico/math/random.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/vegetation/terrain_plant_kind.hpp>
#include <pico/terrain/vegetation/terrain_plant_placement.hpp>

#include <cstdint>
#include <optional>

namespace pico
{

class LoadedTerrain;

enum class TerrainPlantPlaces : std::uint8_t
{
    MATCHING,
    ANYWHERE,
};

class TerrainPlantSeeder
{
public:
    TerrainPlantSeeder(const LoadedTerrain& terrain, const TerrainPlantKind& kind, TerrainPlantPlaces places) noexcept
        : terrain_(terrain), kind_(kind), places_(places)
    {
    }

    [[nodiscard]] float demand_at(const Vec2& position) const noexcept;
    [[nodiscard]] std::optional<PlacedTerrainPlant> try_grow(const Vec2& position, float demand,
                                                             RandomSequence& random) const;

private:
    [[nodiscard]] float supply_at(const Vec2& position, float height, const Vec3& normal) const;

    const LoadedTerrain& terrain_;
    const TerrainPlantKind& kind_;
    TerrainPlantPlaces places_;
};

}
