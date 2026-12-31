#pragma once

#include <pico/math/types.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

class TerrainHeightChanges
{
public:
    TerrainHeightChanges() = default;
    TerrainHeightChanges(const UVec2& size, std::uint32_t samples_per_cell, std::vector<float> changes) noexcept;

    [[nodiscard]] float at(const IVec2& sample) const noexcept;

private:
    [[nodiscard]] float load(std::int32_t x, std::int32_t z) const noexcept;

    IVec2 size_{0};
    std::int32_t samples_per_cell_ = 1;
    std::vector<float> changes_;
};

}
