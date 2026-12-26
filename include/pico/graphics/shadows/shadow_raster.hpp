#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

inline constexpr std::uint32_t MAX_SHADOW_RASTERS_PER_PASS = 32;

struct ShadowRasterRange
{
    std::uint32_t first = 0;
    std::uint32_t count = 0;
};

class ShadowRasters
{
public:
    void clear() noexcept
    {
        views_.clear();
        rects_.clear();
    }
    void add(const GpuShadowView& view, const Rect& rect)
    {
        views_.push_back(view);
        rects_.push_back(rect);
    }
    [[nodiscard]] std::uint32_t size() const noexcept { return static_cast<std::uint32_t>(views_.size()); }
    [[nodiscard]] ShadowRasterRange since(std::uint32_t first) const noexcept { return {first, size() - first}; }
    [[nodiscard]] std::span<const GpuShadowView> views() const noexcept { return views_; }
    [[nodiscard]] std::span<const Rect> rects(const ShadowRasterRange& range) const noexcept
    {
        return std::span(rects_).subspan(range.first, range.count);
    }

private:
    std::vector<GpuShadowView> views_;
    std::vector<Rect> rects_;
};

}
