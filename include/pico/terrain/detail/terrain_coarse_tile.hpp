#pragma once

#include <pico/terrain/terrain_sample_rect.hpp>
#include <pico/terrain/terrain_tiles.hpp>

namespace pico::detail
{

void refresh_coarse_tile(const TerrainTiles& tiles, const TerrainTileId& id, const TerrainSampleRect& changed,
                         TerrainTile& tile);

}
