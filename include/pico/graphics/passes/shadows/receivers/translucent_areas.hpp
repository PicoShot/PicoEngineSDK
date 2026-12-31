#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/math/aabb.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstdint>
#include <span>

namespace pico
{
class RenderScene;
}

namespace pico::detail
{

class WaterSystem;

struct TranslucentArea
{
    Vec4 low{0.0f};
    Vec4 high{0.0f};
};

class TranslucentAreas
{
public:
    static constexpr std::uint32_t MOST_AREAS = 32;

    void add(const Aabb& bounds) noexcept;

    [[nodiscard]] std::span<const TranslucentArea> all() const noexcept { return std::span(areas_).first(count_); }
    [[nodiscard]] std::uint32_t count() const noexcept { return count_; }

private:
    std::array<TranslucentArea, MOST_AREAS> areas_{};
    std::uint32_t count_ = 0;
};

[[nodiscard]] TranslucentAreas find_translucent_areas(const RenderScene& scene, const WaterSystem& waters,
                                                      RenderLayerMask layers, const Mat4& view_projection);

}
