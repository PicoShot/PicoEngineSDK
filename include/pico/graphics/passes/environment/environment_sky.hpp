#pragma once

#include <pico/graphics/passes/environment/sky_images.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/sky/sky_lights.hpp>

#include <glm/ext/vector_double2.hpp>
#include <glm/ext/vector_double3.hpp>

#include <cstdint>

namespace pico::detail
{

enum class SkyChange : std::uint8_t
{
    NONE,
    GRADUAL,
    SUDDEN
};

struct EnvironmentSky
{
    Sky sky;
    SkyImages images;
    SkyLights lights;
    glm::dvec2 cloud_drift{0.0};
    Vec3 viewer{0.0f};

    [[nodiscard]] SkyChange change_since(const EnvironmentSky& earlier) const noexcept;

private:
    [[nodiscard]] bool has_same_settings(const EnvironmentSky& other) const noexcept;
    [[nodiscard]] bool is_lit_by_sun() const noexcept;
    [[nodiscard]] glm::dvec3 viewer_among_clouds() const noexcept;
};

}
