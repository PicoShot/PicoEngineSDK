#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

namespace pico
{

class TerrainStroke;

struct TerrainRamp
{
    Vec3 start{0.0f};
    Vec3 end{0.0f};
    float width = 10.0f;
    float falloff = 0.5f;
};

PICO_API bool build_terrain_ramp(TerrainStroke& stroke, const TerrainRamp& ramp);

}
