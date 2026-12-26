#pragma once

#include <pico/graphics/sky/cloud_sky.hpp>

#include <glm/ext/vector_double2.hpp>

namespace pico::detail
{

class CloudDrift
{
public:
    void advance(const CloudSettings& clouds, double seconds) noexcept;

    [[nodiscard]] glm::dvec2 meters() const noexcept { return meters_; }

private:
    glm::dvec2 meters_{0.0};
};

}
