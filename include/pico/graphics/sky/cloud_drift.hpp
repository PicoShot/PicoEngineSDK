#pragma once

#include <pico/graphics/sky/sky.hpp>

#include <glm/ext/vector_double2.hpp>

namespace pico::detail
{

struct CloudDrift
{
    glm::dvec2 clouds{0.0};
    glm::dvec2 high_clouds{0.0};

    void advance(const SkyLayers& layers, double seconds) noexcept;
};

}
