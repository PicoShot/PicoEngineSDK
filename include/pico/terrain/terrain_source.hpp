#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/terrain/loaded_terrain.hpp>

namespace pico
{

class TerrainSource
{
public:
    virtual ~TerrainSource() = default;

    [[nodiscard]] virtual TerrainRef find(AssetId terrain) = 0;
};

}
