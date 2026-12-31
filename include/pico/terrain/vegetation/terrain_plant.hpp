#pragma once

#include <cstdint>

namespace pico
{

struct TerrainPlant
{
    std::uint16_t x = 0;
    std::uint16_t z = 0;
    std::uint16_t height = 0;
    std::uint8_t kind = 0;
    std::uint8_t variation = 0;
    std::int16_t turn_cos = 32767;
    std::int16_t turn_sin = 0;
    std::int8_t lean_x = 0;
    std::int8_t lean_z = 0;
    std::uint8_t width = 128;
    std::uint8_t tallness = 128;

    bool operator==(const TerrainPlant&) const = default;
};
static_assert(sizeof(TerrainPlant) == 16);

}
