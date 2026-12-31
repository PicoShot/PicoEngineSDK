#pragma once

#include <pico/reflection/describe.hpp>

#include <glm/trigonometric.hpp>

#include <cstdint>

namespace pico
{

enum class TerrainErosionDetail : std::uint8_t
{
    COARSE,
    MEDIUM,
    FINE,
};

struct TerrainErosion
{
    float strength = 0.5f;
    float deposition = 0.3f;
    float smoothing = 0.1f;
    float steepest = glm::radians(50.0f);
    TerrainErosionDetail detail = TerrainErosionDetail::MEDIUM;

    [[nodiscard]] constexpr std::uint32_t largest_side() const noexcept
    {
        return 512u << static_cast<std::uint32_t>(detail);
    }

    bool operator==(const TerrainErosion&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainErosionDetail>)
{
    using enum TerrainErosionDetail;
    return reflect::enumeration<TerrainErosionDetail>("TerrainErosionDetail",
                                                      {{COARSE, "Coarse"}, {MEDIUM, "Medium"}, {FINE, "Fine"}});
}

constexpr auto describe(reflect::TypeTag<TerrainErosion>)
{
    using Erosion = TerrainErosion;
    return reflect::type<Erosion>(
        "TerrainErosion", {.display_name = "Erosion"},
        reflect::field<&Erosion::strength>(
            "strength", {.display_range = {0.0f, 1.0f}, .tooltip = "How deep rain cuts valleys into the slopes"}),
        reflect::field<&Erosion::deposition>(
            "deposition",
            {.display_range = {0.0f, 1.0f}, .tooltip = "How much of the worn ground settles in the valleys again"}),
        reflect::field<&Erosion::smoothing>("smoothing", {.display_range = {0.0f, 1.0f}}),
        reflect::field<&Erosion::steepest>("steepest", {.display_name = "Steepest Slope",
                                                        .display_range = {15.0f, 85.0f},
                                                        .display_format = "%.0f deg",
                                                        .angle_degrees = true,
                                                        .tooltip = "Steeper ground slides down"}),
        reflect::field<&Erosion::detail>("detail", {.tooltip = "Finer valleys take longer to compute"}));
}

}
