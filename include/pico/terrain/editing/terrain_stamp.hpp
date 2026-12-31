#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico
{

class TerrainStroke;

enum class TerrainStampShape : std::uint8_t
{
    HILL,
    MOUNTAIN,
    MESA,
    CRATER,
    RIDGE,
};

struct TerrainStamp
{
    TerrainStampShape shape = TerrainStampShape::HILL;
    float radius = 60.0f;
    float height = 30.0f;
    float turn = 0.0f;
    std::uint32_t seed = 0;
    bool keep_higher_ground = false;
};

[[nodiscard]] PICO_API float terrain_stamp_height(const TerrainStamp& stamp, const Vec2& offset) noexcept;
PICO_API bool stamp_terrain(TerrainStroke& stroke, const TerrainStamp& stamp, const Vec2& center);

}
