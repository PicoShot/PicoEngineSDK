#pragma once

#include <pico/assets/material_stream.hpp>
#include <pico/terrain/loaded_terrain.hpp>

#include <span>
#include <vector>

namespace pico::detail
{

struct ShownTerrainLayers
{
    std::span<const TerrainLayer> layers;
    std::span<const TerrainLayerAssets> assets;
};

class TerrainLayerLoad
{
public:
    TerrainLayerLoad(MaterialStream& materials, std::span<const TerrainLayer> layers,
                     const ShownTerrainLayers& shown = {});

    [[nodiscard]] bool is_finished() const noexcept;
    [[nodiscard]] std::vector<TerrainLayerAssets> assets() const;

private:
    struct Layer
    {
        MaterialHandle material;
        TextureHandle height_map;
        TerrainLayerAssets shown;

        [[nodiscard]] bool is_finished() const noexcept;
        [[nodiscard]] TerrainLayerAssets assets() const;
    };

    std::vector<Layer> layers_;
};

}
