#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/shadows/shadow_cascades.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstddef>

namespace pico::detail
{

struct SightLimit
{
    const Camera& camera;
    float aspect = 1.0f;
    float distance = 0.0f;
};

class LightSpaceView
{
public:
    PICO_API LightSpaceView(const SightLimit& sight, const LightAxes& axes) noexcept;

    [[nodiscard]] PICO_API bool touches(const Vec2& square_center, float half_width) const noexcept;

private:
    static constexpr std::size_t CORNERS = 5;
    static constexpr std::size_t AXES = CORNERS * (CORNERS - 1) / 2 + 2;

    struct Extent
    {
        Vec2 axis{0.0f};
        float first = 0.0f;
        float last = 0.0f;
    };

    std::array<Extent, AXES> extents_;
};

}
