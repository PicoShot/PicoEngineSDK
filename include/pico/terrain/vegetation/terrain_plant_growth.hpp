#pragma once

#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr float MIN_PLANT_SPACING = 0.25f;
inline constexpr float MAX_PLANT_SPACING = 100.0f;
inline constexpr std::uint32_t EVERY_TERRAIN_LAYER = ~0u;

struct TerrainPlantGrowth
{
    float spacing = 4.0f;
    float min_size = 0.8f;
    float max_size = 1.2f;
    bool random_turn = true;
    float follow_slope = 0.0f;
    std::uint32_t layers = EVERY_TERRAIN_LAYER;

    [[nodiscard]] constexpr bool grows_on(std::uint32_t layer) const noexcept { return (layers >> layer & 1u) != 0; }
    constexpr void set_grows_on(std::uint32_t layer, bool grows) noexcept
    {
        layers = grows ? layers | 1u << layer : layers & ~(1u << layer);
    }

    bool operator==(const TerrainPlantGrowth&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainPlantGrowth>)
{
    using Growth = TerrainPlantGrowth;
    return reflect::type<Growth>(
        "TerrainPlantGrowth", {.display_name = "Growth"},
        reflect::field<&Growth::spacing>("spacing", {.display_range = {MIN_PLANT_SPACING, MAX_PLANT_SPACING},
                                                     .display_step = 0.05f,
                                                     .display_format = "%.2f m",
                                                     .tooltip = "The smallest distance between two of these plants"}),
        reflect::field<&Growth::min_size>("min_size", {.display_range = {0.1f, 10.0f}, .display_step = 0.01f}),
        reflect::field<&Growth::max_size>("max_size", {.display_range = {0.1f, 10.0f}, .display_step = 0.01f}),
        reflect::field<&Growth::random_turn>("random_turn"),
        reflect::field<&Growth::follow_slope>(
            "follow_slope",
            {.display_range = {0.0f, 1.0f}, .tooltip = "0 grows straight up, 1 leans like the ground below"}),
        reflect::field<&Growth::layers>("layers", {.hidden = true}));
}

}
