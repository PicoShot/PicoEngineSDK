#pragma once

#include <pico/math/types.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

class PlantCellMarks
{
public:
    explicit PlantCellMarks(const UVec2& cells);

    void mark_around(const Vec2& cell, float reach);
    void mark_all();
    void clear() noexcept;

    [[nodiscard]] std::span<const UVec2> cells() const noexcept { return marked_; }

private:
    void mark(const UVec2& cell);
    [[nodiscard]] std::size_t index_of(const UVec2& cell) const noexcept
    {
        return std::size_t{cell.y} * count_.x + cell.x;
    }

    UVec2 count_;
    std::vector<std::uint8_t> is_marked_;
    std::vector<UVec2> marked_;
};

}
