#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/vegetation/terrain_plant.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace pico
{

struct TerrainPlantRun
{
    std::uint32_t kind = 0;
    std::uint32_t first = 0;
    std::uint32_t count = 0;
    std::uint16_t lowest = 0;
    std::uint16_t highest = 0;
    std::uint8_t largest = 0;
};

class PICO_API TerrainPlantList
{
public:
    explicit TerrainPlantList(std::vector<TerrainPlant> plants, std::vector<TerrainPlant> under_paths = {});

    [[nodiscard]] std::span<const TerrainPlant> plants() const noexcept { return plants_; }
    [[nodiscard]] std::span<const TerrainPlant> plants(const TerrainPlantRun& run) const noexcept
    {
        return plants().subspan(run.first, run.count);
    }
    [[nodiscard]] std::span<const TerrainPlantRun> runs() const noexcept { return runs_; }
    [[nodiscard]] std::span<const TerrainPlant> under_paths() const noexcept { return under_paths_; }
    [[nodiscard]] std::size_t size() const noexcept { return plants_.size(); }
    [[nodiscard]] bool empty() const noexcept { return plants_.empty() && under_paths_.empty(); }

private:
    std::vector<TerrainPlant> plants_;
    std::vector<TerrainPlant> under_paths_;
    std::vector<TerrainPlantRun> runs_;
};

using TerrainPlantListRef = std::shared_ptr<const TerrainPlantList>;

[[nodiscard]] PICO_API std::vector<TerrainPlant> all_terrain_plants(const TerrainPlantListRef& list);
[[nodiscard]] PICO_API bool same_terrain_plants(const TerrainPlantListRef& left, const TerrainPlantListRef& right);

}
