#pragma once

#include <pico/core/result.hpp>
#include <pico/jobs/job_handle.hpp>
#include <pico/terrain/terrain_tile.hpp>

namespace pico
{

class TerrainTileSource
{
public:
    virtual ~TerrainTileSource() = default;

    [[nodiscard]] virtual JobFuture<Result<TerrainTileRef>> load(const TerrainTileId& tile) = 0;
};

}
