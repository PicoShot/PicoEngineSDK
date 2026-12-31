#pragma once

#include <pico/core/api.hpp>
#include <pico/math/ray.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/terrain_tiles.hpp>

#include <cstdint>
#include <limits>
#include <optional>

namespace pico
{

enum class TerrainHoles : std::uint8_t
{
    OPEN,
    FILLED,
};

struct TerrainRayHit
{
    Vec3 position{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
    float distance = 0.0f;
};

[[nodiscard]] PICO_API std::optional<float> terrain_height_at(const TerrainTiles& tiles, const Vec2& position);
[[nodiscard]] PICO_API std::optional<float> terrain_height_under_paths(const TerrainTiles& tiles, const Vec2& position);
[[nodiscard]] PICO_API std::optional<Vec3> terrain_normal_at(const TerrainTiles& tiles, const Vec2& position);
[[nodiscard]] PICO_API std::optional<TerrainGround> terrain_ground_at(const TerrainTiles& tiles, const Vec2& position);
[[nodiscard]] PICO_API std::optional<TerrainRayHit> raycast_terrain(
    const TerrainTiles& tiles, const Ray& ray, float max_distance = std::numeric_limits<float>::max(),
    TerrainHoles holes = TerrainHoles::OPEN);

}
