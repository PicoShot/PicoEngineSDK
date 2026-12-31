#pragma once

#include <pico/math/types.hpp>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace pico
{

struct TerrainImage
{
    static constexpr std::uint16_t WHITE = std::numeric_limits<std::uint16_t>::max();

    UVec2 size{0};
    std::vector<std::uint16_t> values;

    TerrainImage() = default;
    explicit TerrainImage(const UVec2& size) : size(size), values(std::size_t{size.x} * size.y) {}

    [[nodiscard]] std::uint16_t at(std::uint32_t x, std::uint32_t row) const noexcept { return values[index(x, row)]; }
    [[nodiscard]] std::uint16_t& at(std::uint32_t x, std::uint32_t row) noexcept { return values[index(x, row)]; }

    bool operator==(const TerrainImage&) const = default;

private:
    [[nodiscard]] std::size_t index(std::uint32_t x, std::uint32_t row) const noexcept
    {
        return std::size_t{row} * size.x + x;
    }
};

}
