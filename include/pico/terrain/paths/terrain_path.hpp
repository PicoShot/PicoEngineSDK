#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/terrain/paths/terrain_path_water.hpp>
#include <pico/terrain/terrain_ground.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace pico
{

inline constexpr std::uint32_t NO_TERRAIN_LAYER = MAX_TERRAIN_LAYERS;

struct TerrainPathSettings
{
    float width = 6.0f;
    float side_width = 8.0f;
    float depth = 0.0f;
    bool raise_ground = true;
    bool lower_ground = true;
    bool closed = false;
    bool clear_plants = true;
    float plant_distance = 1.0f;
    std::uint32_t layer = NO_TERRAIN_LAYER;
    std::uint32_t side_layer = NO_TERRAIN_LAYER;

    bool operator==(const TerrainPathSettings&) const = default;
};

struct TerrainPathPoint
{
    Vec3 position{0.0f};
    float width = 1.0f;

    bool operator==(const TerrainPathPoint&) const = default;
};

struct TerrainPath
{
    std::string name = "Road";
    TerrainPathSettings settings;
    TerrainPathWater water;
    std::vector<TerrainPathPoint> points;

    [[nodiscard]] PICO_API Result<> validate() const;
    PICO_API void forget_layer(std::uint32_t slot) noexcept;

    bool operator==(const TerrainPath&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainPathSettings>)
{
    using Settings = TerrainPathSettings;
    return reflect::type<Settings>(
        "TerrainPathSettings", {.display_name = "Terrain Path"},
        reflect::field<&Settings::width>("width", {.display_range = {0.5f, 200.0f}, .display_format = "%.1f m"}),
        reflect::field<&Settings::side_width>("side_width",
                                              {.display_range = {0.0f, 200.0f},
                                               .display_format = "%.1f m",
                                               .tooltip = "How far the ground beside the path is smoothed towards it"}),
        reflect::field<&Settings::depth>(
            "depth", {.display_range = {0.0f, 50.0f},
                      .display_format = "%.1f m",
                      .tooltip = "Digs a bed that is deepest in the middle, for rivers and ditches"}),
        reflect::field<&Settings::raise_ground>("raise_ground", {.tooltip = "Fills up ground below the path"}),
        reflect::field<&Settings::lower_ground>("lower_ground", {.tooltip = "Cuts into ground above the path"}),
        reflect::field<&Settings::closed>("closed", {.tooltip = "Joins the last point to the first"}),
        reflect::field<&Settings::clear_plants>(
            "clear_plants", {.tooltip = "Hides plants on the path. They come back when the path moves away"}),
        reflect::field<&Settings::plant_distance>("plant_distance",
                                                  {.display_range = {0.0f, 50.0f},
                                                   .display_format = "%.1f m",
                                                   .shown_when = reflect::when("clear_plants"),
                                                   .tooltip = "How far plants stay away from the edge of the path"}),
        reflect::field<&Settings::layer>("layer", {.hidden = true}),
        reflect::field<&Settings::side_layer>("side_layer", {.hidden = true}));
}

}
