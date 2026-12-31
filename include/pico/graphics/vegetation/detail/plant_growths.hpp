#pragma once

#include <pico/graphics/vegetation/detail/gpu_plant_data.hpp>
#include <pico/terrain/vegetation/terrain_plant.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

class PlantGrowths
{
public:
    void clear() noexcept;

    [[nodiscard]] std::uint32_t add_plants(std::span<const TerrainPlant> plants);
    void add(const GpuPlantGrowth& growth, std::uint32_t count);

    [[nodiscard]] bool empty() const noexcept { return groups_.empty(); }
    [[nodiscard]] std::span<const TerrainPlant> plants() const noexcept { return plants_; }
    [[nodiscard]] std::span<const GpuPlantGrowth> growths() const noexcept { return growths_; }
    [[nodiscard]] std::span<const GpuPlantGroup> groups() const noexcept { return groups_; }

private:
    std::vector<TerrainPlant> plants_;
    std::vector<GpuPlantGrowth> growths_;
    std::vector<GpuPlantGroup> groups_;
};

}
