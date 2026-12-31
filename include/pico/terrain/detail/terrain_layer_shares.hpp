#pragma once

#include <pico/terrain/terrain_ground.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace pico::detail
{

class TerrainLayerShares
{
public:
    void add(std::uint32_t layer, float amount) noexcept;
    void add(const TerrainGround& ground, float share) noexcept;
    void cover(std::uint32_t layer, float amount) noexcept;

    [[nodiscard]] TerrainGround strongest_two() const noexcept;

private:
    struct Share
    {
        std::uint32_t layer;
        float amount;
    };

    std::array<Share, MAX_TERRAIN_LAYERS> shares_;
    std::size_t count_ = 0;
};

}
