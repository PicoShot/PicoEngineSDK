#pragma once

#include <pico/graphics/detail/range_allocator.hpp>

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace pico::detail
{

struct PlantSlotRange
{
    std::uint32_t first = 0;
    std::uint32_t count = 0;
};

class PlantSlots
{
public:
    static constexpr std::uint32_t MOST_OBJECTS = 1u << 19u;

    [[nodiscard]] std::optional<PlantSlotRange> take(std::uint32_t count);
    void give_back(const PlantSlotRange& range) { given_back_.push_back(range); }
    void reuse_given_back();

    [[nodiscard]] std::span<const PlantSlotRange> given_back() const noexcept { return given_back_; }
    [[nodiscard]] std::uint32_t used_end() const noexcept { return static_cast<std::uint32_t>(ranges_.used_end()); }

private:
    RangeAllocator ranges_{MOST_OBJECTS};
    std::vector<PlantSlotRange> given_back_;
};

}
