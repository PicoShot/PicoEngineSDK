#pragma once

#include <pico/graphics/vegetation/detail/canopy/canopy_layout.hpp>
#include <pico/graphics/vegetation/detail/canopy/plant_crown.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/loaded_terrain.hpp>

#include <span>
#include <vector>

namespace pico::detail
{

class CanopyPainter
{
public:
    CanopyPainter(const LoadedTerrain& terrain, std::span<const PlantCrown> crowns, const CanopyLayout& layout)
        : terrain_(terrain), crowns_(crowns), layout_(layout), leaves_(layout.texels_in_tile())
    {
    }

    void paint(const UVec2& tile, std::span<GpuCanopyTexel> texels);

private:
    struct Leaves
    {
        float open = 1.0f;
        float weight = 0.0f;
        float top = 0.0f;
        float depth = 0.0f;
    };

    void add_plants_of(const UVec2& tile, const IVec2& offset);
    void add(const TerrainPlant& plant, const PlantCrown& crown, const IVec2& offset);
    [[nodiscard]] GpuCanopyTexel pack(const Leaves& leaves) const noexcept;

    const LoadedTerrain& terrain_;
    std::span<const PlantCrown> crowns_;
    const CanopyLayout& layout_;
    std::vector<Leaves> leaves_;
};

}
