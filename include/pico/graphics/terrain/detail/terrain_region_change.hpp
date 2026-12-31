#pragma once

#include <pico/math/types.hpp>

#include <limits>

namespace pico::detail
{

struct TerrainRegionChange
{
    static constexpr float NEW_GROUND = std::numeric_limits<float>::infinity();

    Vec3 low{0.0f};
    Vec3 high{0.0f};
    float moved_by = NEW_GROUND;
    bool looks_different = true;
};

}
