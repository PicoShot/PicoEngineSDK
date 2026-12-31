#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/loaded_terrain.hpp>

namespace pico::detail
{

class Simulation;

struct TerrainPlace
{
    TerrainRef terrain;
    Simulation* simulation = nullptr;
    Vec3 position{0.0f};

    bool operator==(const TerrainPlace&) const = default;
};

}
