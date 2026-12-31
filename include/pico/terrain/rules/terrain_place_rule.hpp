#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <glm/trigonometric.hpp>

#include <cstdint>

namespace pico
{

struct TerrainPlaceRule
{
    bool enabled = false;
    float strength = 1.0f;
    bool limit_height = false;
    float min_height = 0.0f;
    float max_height = 100.0f;
    float height_fade = 10.0f;
    bool limit_slope = false;
    float min_slope = glm::radians(30.0f);
    float max_slope = glm::radians(90.0f);
    float slope_fade = glm::radians(8.0f);
    bool limit_direction = false;
    float direction = 0.0f;
    float direction_width = glm::radians(120.0f);
    float direction_fade = glm::radians(30.0f);
    float patchiness = 0.0f;
    float patch_size = 20.0f;

    bool operator==(const TerrainPlaceRule&) const = default;
};

struct TerrainSurfacePoint
{
    Vec2 position{0.0f};
    float height = 0.0f;
    Vec2 climb{0.0f};
};

struct TerrainSurfaceAngles
{
    float slope = 0.0f;
    float direction = 0.0f;
};

[[nodiscard]] TerrainSurfaceAngles measure_surface_angles(const Vec2& climb) noexcept;
[[nodiscard]] float place_rule_amount(const TerrainPlaceRule& rule, std::uint32_t seed,
                                      const TerrainSurfacePoint& point, const TerrainSurfaceAngles& angles) noexcept;

constexpr auto describe(reflect::TypeTag<TerrainPlaceRule>)
{
    using Rule = TerrainPlaceRule;
    constexpr auto HEIGHT = reflect::when("limit_height");
    constexpr auto SLOPE = reflect::when("limit_slope");
    constexpr auto DIRECTION = reflect::when("limit_direction");
    return reflect::type<Rule>(
        "TerrainPlaceRule", {.display_name = "Terrain Place Rule"},
        reflect::field<&Rule::enabled>("enabled", {.hidden = true}),
        reflect::field<&Rule::strength>("strength", {.display_range = {0.0f, 1.0f}}),
        reflect::field<&Rule::limit_height>("limit_height"),
        reflect::field<&Rule::min_height>("min_height", {.display_format = "%.1f m", .shown_when = HEIGHT}),
        reflect::field<&Rule::max_height>("max_height", {.display_format = "%.1f m", .shown_when = HEIGHT}),
        reflect::field<&Rule::height_fade>("height_fade",
                                           {.display_range = {0.0f, 200.0f},
                                            .display_format = "%.1f m",
                                            .shown_when = HEIGHT,
                                            .tooltip = "How gradually it fades out above and below the limits"}),
        reflect::field<&Rule::limit_slope>("limit_slope"),
        reflect::field<&Rule::min_slope>(
            "min_slope",
            {.display_range = {0.0f, 90.0f}, .display_format = "%.0f deg", .angle_degrees = true, .shown_when = SLOPE}),
        reflect::field<&Rule::max_slope>(
            "max_slope",
            {.display_range = {0.0f, 90.0f}, .display_format = "%.0f deg", .angle_degrees = true, .shown_when = SLOPE}),
        reflect::field<&Rule::slope_fade>(
            "slope_fade",
            {.display_range = {0.0f, 45.0f}, .display_format = "%.0f deg", .angle_degrees = true, .shown_when = SLOPE}),
        reflect::field<&Rule::limit_direction>(
            "limit_direction", {.tooltip = "Only slopes that face one way, like snow on the shaded side"}),
        reflect::field<&Rule::direction>("direction", {.display_range = {0.0f, 360.0f},
                                                       .display_format = "%.0f deg",
                                                       .angle_degrees = true,
                                                       .shown_when = DIRECTION,
                                                       .tooltip = "0 faces +Z, 90 faces +X"}),
        reflect::field<&Rule::direction_width>("direction_width", {.display_range = {0.0f, 360.0f},
                                                                   .display_format = "%.0f deg",
                                                                   .angle_degrees = true,
                                                                   .shown_when = DIRECTION}),
        reflect::field<&Rule::direction_fade>("direction_fade", {.display_range = {0.0f, 90.0f},
                                                                 .display_format = "%.0f deg",
                                                                 .angle_degrees = true,
                                                                 .shown_when = DIRECTION}),
        reflect::field<&Rule::patchiness>(
            "patchiness", {.display_range = {0.0f, 1.0f}, .tooltip = "Leaves gaps, so that it grows in patches"}),
        reflect::field<&Rule::patch_size>("patch_size", {.display_range = {1.0f, 200.0f}, .display_format = "%.0f m"}));
}

}
