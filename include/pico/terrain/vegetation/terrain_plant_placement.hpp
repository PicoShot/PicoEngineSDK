#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/terrain_shape.hpp>
#include <pico/terrain/terrain_tiles.hpp>
#include <pico/terrain/vegetation/terrain_plant.hpp>
#include <pico/terrain/vegetation/terrain_plant_list.hpp>
#include <pico/world/components/core/transform.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

struct TerrainPlantPlacement
{
    std::uint32_t kind = 0;
    Vec3 position{0.0f};
    float turn = 0.0f;
    Vec2 lean{0.0f};
    float width = 1.0f;
    float tallness = 1.0f;
    std::uint8_t variation = 0;
};

struct TerrainPlantArea
{
    Vec2 low{0.0f};
    Vec2 high{0.0f};

    [[nodiscard]] static TerrainPlantArea around(const Vec2& center, float radius) noexcept
    {
        return {.low = center - radius, .high = center + radius};
    }
};

struct PlacedTerrainPlant
{
    UVec2 tile{0};
    TerrainPlant plant;
};

[[nodiscard]] PICO_API float terrain_plant_size(std::uint8_t packed) noexcept;
[[nodiscard]] PICO_API float terrain_plant_place_step(const TerrainShape& shape) noexcept;
[[nodiscard]] PICO_API Vec2 terrain_plant_tile_corner(const TerrainShape& shape, const UVec2& tile) noexcept;

[[nodiscard]] PICO_API std::vector<UVec2> terrain_plant_tiles(const TerrainShape& shape, const TerrainPlantArea& area);

[[nodiscard]] PICO_API PlacedTerrainPlant place_terrain_plant(const TerrainShape& shape,
                                                              const TerrainPlantPlacement& placement) noexcept;
[[nodiscard]] PICO_API Vec3 terrain_plant_position(const TerrainShape& shape, const UVec2& tile,
                                                   const TerrainPlant& plant) noexcept;

[[nodiscard]] PICO_API Transform terrain_plant_transform(const TerrainShape& shape, const UVec2& tile,
                                                         const TerrainPlant& plant) noexcept;

[[nodiscard]] PICO_API TerrainPlantListRef put_plants_on_ground(const TerrainTiles& tiles, const UVec2& tile,
                                                                const TerrainPlantListRef& plants);

}
