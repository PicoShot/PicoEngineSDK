#pragma once

#include <pico/graphics/vegetation/detail/plant_form.hpp>
#include <pico/terrain/terrain_detail.hpp>

#include <cstdint>
#include <map>
#include <span>
#include <vector>

namespace pico::detail
{

struct PlantSearchPlace
{
    std::vector<TerrainViewer> viewers;
    std::uint64_t revision = 0;
    bool found_everything = false;
};

struct ShownPlantForm
{
    PlantForm form;
    std::vector<std::uint32_t> parts;
    PlantSearchPlace searched;

    [[nodiscard]] float free_movement() const noexcept;
    [[nodiscard]] bool is_up_to_date(std::span<const TerrainViewer> viewers, std::uint64_t revision) const;
};

using ShownPlantForms = std::map<std::uint32_t, ShownPlantForm>;

}
