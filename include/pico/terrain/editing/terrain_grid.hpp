#pragma once

#include <pico/terrain/terrain_sample_rect.hpp>

#include <glm/common.hpp>

#include <cstddef>
#include <vector>

namespace pico
{

template <class Value> class TerrainGrid
{
public:
    explicit TerrainGrid(const TerrainSampleRect& rect, const Value& value = {})
        : rect_(rect), values_(sample_count(rect), value)
    {
    }

    [[nodiscard]] const TerrainSampleRect& rect() const noexcept { return rect_; }
    [[nodiscard]] const Value& at(const IVec2& sample) const noexcept { return values_[index_of(sample)]; }
    [[nodiscard]] Value& at(const IVec2& sample) noexcept { return values_[index_of(sample)]; }
    [[nodiscard]] const Value& nearest(const IVec2& sample) const noexcept
    {
        return at(glm::clamp(sample, rect_.first, rect_.last()));
    }

private:
    [[nodiscard]] static std::size_t sample_count(const TerrainSampleRect& rect) noexcept
    {
        return rect.empty() ? 0 : static_cast<std::size_t>(rect.size().x) * static_cast<std::size_t>(rect.size().y);
    }
    [[nodiscard]] std::size_t index_of(const IVec2& sample) const noexcept
    {
        const IVec2 place = sample - rect_.first;
        return static_cast<std::size_t>(place.y) * static_cast<std::size_t>(rect_.size().x) +
               static_cast<std::size_t>(place.x);
    }

    TerrainSampleRect rect_;
    std::vector<Value> values_;
};

}
