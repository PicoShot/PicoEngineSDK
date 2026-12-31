#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/terrain_shape.hpp>
#include <pico/terrain/terrain_tile.hpp>

#include <vector>

namespace pico
{

class PICO_API TerrainTiles
{
public:
    explicit TerrainTiles(const TerrainShape& shape);

    [[nodiscard]] const TerrainShape& shape() const noexcept { return shape_; }

    void set_info(const TerrainTileId& id, const TerrainTileInfo& info);
    void set_tile(const TerrainTileId& id, TerrainTileRef tile);
    void unload(const TerrainTileId& id);

    [[nodiscard]] const TerrainTileInfo& info(const TerrainTileId& id) const;
    [[nodiscard]] const TerrainTileRef& tile(const TerrainTileId& id) const;
    [[nodiscard]] bool has_loaded_children(const TerrainTileId& id) const;

private:
    [[nodiscard]] std::uint32_t slot(const TerrainTileId& id) const;

    TerrainShape shape_;
    std::vector<TerrainTileInfo> infos_;
    std::vector<TerrainTileRef> tiles_;
};

}
