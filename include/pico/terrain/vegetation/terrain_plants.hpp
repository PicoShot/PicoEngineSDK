#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/vegetation/terrain_plant_list.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pico
{

class PICO_API TerrainPlants
{
public:
    explicit TerrainPlants(const UVec2& tiles);

    [[nodiscard]] const UVec2& tiles() const noexcept { return tiles_; }
    [[nodiscard]] const TerrainPlantListRef& in_tile(const UVec2& tile) const noexcept;
    [[nodiscard]] std::size_t count() const noexcept { return count_; }
    [[nodiscard]] std::size_t count_of(std::uint32_t kind) const noexcept;
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

    void set(const UVec2& tile, TerrainPlantListRef plants);

private:
    [[nodiscard]] std::size_t index_of(const UVec2& tile) const noexcept;

    UVec2 tiles_;
    std::vector<TerrainPlantListRef> lists_;
    std::size_t count_ = 0;
    std::uint64_t revision_ = 0;
};

}
