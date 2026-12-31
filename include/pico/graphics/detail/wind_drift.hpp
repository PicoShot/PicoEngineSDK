#pragma once

#include <pico/graphics/wind.hpp>
#include <pico/math/types.hpp>

#include <glm/ext/vector_double2.hpp>

namespace pico::detail
{

[[nodiscard]] Vec2 wind_velocity(const WindSettings& wind) noexcept;

class WindDrift
{
public:
    void advance(const WindSettings& wind, double seconds) noexcept;

    [[nodiscard]] Vec2 metres() const noexcept { return metres_; }

private:
    glm::dvec2 metres_{0.0};
};

}
