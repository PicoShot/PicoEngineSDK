#pragma once

#include <pico/graphics/vegetation/detail/plant_area.hpp>
#include <pico/graphics/vegetation/detail/shown_plant_form.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/terrain/terrain_detail.hpp>

#include <compare>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

struct PlantCellKey
{
    std::uint32_t form = 0;
    std::uint32_t x = 0;
    std::uint32_t z = 0;
    std::uint32_t cell = 0;

    [[nodiscard]] UVec2 tile() const noexcept { return {x, z}; }
    auto operator<=>(const PlantCellKey&) const = default;
};

struct PlantCell
{
    PlantCellKey key;
    PlantArea area;
    std::span<const TerrainPlant> plants;
    float distance = 0.0f;
};

class PlantCellSearch
{
public:
    PlantCellSearch(const LoadedTerrain& terrain, std::span<const TerrainViewer> viewers) noexcept
        : terrain_(terrain), viewers_(viewers)
    {
    }

    void search(std::uint32_t form_id, const ShownPlantForm& shown);
    [[nodiscard]] std::vector<PlantCell> take_nearest_first();

private:
    struct Section
    {
        const PlantForm& form;
        const TerrainPlantRun& run;
        PlantCellKey key;
        float margin = 0.0f;
        std::uint32_t level = 0;

        [[nodiscard]] Section quarter(std::uint32_t index) const noexcept;
    };

    void search_tile(const PlantCellKey& tile, const ShownPlantForm& shown);
    void search_section(const Section& section, std::span<const TerrainPlant> plants);
    [[nodiscard]] PlantArea area_of(const Section& section) const noexcept;

    const LoadedTerrain& terrain_;
    std::span<const TerrainViewer> viewers_;
    std::vector<PlantCell> found_;
};

}
