#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/terrain/vegetation/terrain_grass_kind.hpp>

#include <glm/trigonometric.hpp>

namespace pico
{

inline constexpr float MAX_GRASS_DENSITY = 250.0f;
inline constexpr float MAX_GRASS_DISTANCE = 250.0f;

struct TerrainGrass
{
    bool enabled = false;
    float density = 100.0f;
    float height = 0.45f;
    float height_variation = 0.5f;
    float width = 0.008f;
    std::int32_t blades_per_bunch = 4;
    float lean = 0.35f;
    float flexibility = 0.8f;
    float clumping = 0.4f;
    float clump_size = 1.2f;
    float tussocks = 0.6f;
    float tussock_size = 0.4f;
    float steepest_slope = glm::radians(50.0f);
    float visible_distance = 80.0f;
    Vec3 root_color{0.03f, 0.07f, 0.015f};
    Vec3 tip_color{0.22f, 0.36f, 0.08f};
    float color_variation = 0.2f;
    float far_flowers = 0.0f;
    Vec3 far_flower_color{0.8f, 0.58f, 0.1f};
    TerrainGrassKind second_kind;
    TerrainGrassKind third_kind;
    TerrainGrassKind fourth_kind;

    [[nodiscard]] constexpr bool is_valid() const noexcept
    {
        return density > 0.0f && height > 0.0f && clump_size > 0.0f && tussock_size > 0.0f && visible_distance > 0.0f &&
               second_kind.is_valid() && third_kind.is_valid() && fourth_kind.is_valid();
    }
    [[nodiscard]] constexpr bool is_mixed() const noexcept
    {
        return second_kind.enabled || third_kind.enabled || fourth_kind.enabled;
    }

    bool operator==(const TerrainGrass&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainGrass>)
{
    using Grass = TerrainGrass;
    constexpr auto WHEN_ENABLED = reflect::when("enabled");
    return reflect::type<Grass>(
        "TerrainGrass", {.display_name = "Grass"},
        reflect::field<&Grass::enabled>("enabled",
                                        {.display_name = "Grow Grass", .tooltip = "Grass covers this layer"}),
        reflect::field<&Grass::density>("density", {.display_range = {1.0f, MAX_GRASS_DENSITY},
                                                    .display_step = 1.0f,
                                                    .display_format = "%.0f",
                                                    .shown_when = WHEN_ENABLED,
                                                    .tooltip = "Blades on one square metre near the camera"}),
        reflect::field<&Grass::height>("height", {.display_range = {0.02f, 3.0f},
                                                  .display_step = 0.01f,
                                                  .display_format = "%.2f m",
                                                  .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::height_variation>("height_variation",
                                                 {.display_range = {0.0f, 1.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::width>("width", {.display_range = {0.002f, 0.3f},
                                                .display_step = 0.001f,
                                                .display_format = "%.3f m",
                                                .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::blades_per_bunch>("blades_per_bunch",
                                                 {.display_range = {1.0f, static_cast<float>(MAX_BLADES_PER_BUNCH)},
                                                  .shown_when = WHEN_ENABLED,
                                                  .tooltip = "Thin blades that grow from one root near the camera. "
                                                             "Farther away they become one wider blade"}),
        reflect::field<&Grass::lean>("lean", {.display_range = {0.0f, 1.0f},
                                              .shown_when = WHEN_ENABLED,
                                              .tooltip = "How far the blades hang over without wind"}),
        reflect::field<&Grass::flexibility>("flexibility", {.display_range = {0.0f, 1.0f},
                                                            .shown_when = WHEN_ENABLED,
                                                            .tooltip = "How far the wind bends the blades"}),
        reflect::field<&Grass::clumping>("clumping",
                                         {.display_range = {0.0f, 1.0f},
                                          .shown_when = WHEN_ENABLED,
                                          .tooltip = "Makes neighbouring blades grow alike, as wild grass does"}),
        reflect::field<&Grass::clump_size>("clump_size", {.display_range = {0.1f, 10.0f},
                                                          .display_step = 0.05f,
                                                          .display_format = "%.2f m",
                                                          .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::tussocks>("tussocks",
                                         {.display_range = {0.0f, 1.0f},
                                          .shown_when = WHEN_ENABLED,
                                          .tooltip = "Gathers blades into tussocks that fan out from their middle"}),
        reflect::field<&Grass::tussock_size>("tussock_size", {.display_range = {0.1f, 3.0f},
                                                              .display_step = 0.01f,
                                                              .display_format = "%.2f m",
                                                              .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::steepest_slope>("steepest_slope", {.display_range = {0.0f, 90.0f},
                                                                  .display_format = "%.0f deg",
                                                                  .angle_degrees = true,
                                                                  .shown_when = WHEN_ENABLED,
                                                                  .tooltip = "Steeper ground stays bare"}),
        reflect::field<&Grass::visible_distance>("visible_distance",
                                                 {.display_range = {5.0f, MAX_GRASS_DISTANCE},
                                                  .display_step = 1.0f,
                                                  .display_format = "%.0f m",
                                                  .shown_when = WHEN_ENABLED,
                                                  .tooltip = "Grass gets thinner with distance and ends here"}),
        reflect::field<&Grass::root_color>("root_color", {.color = true, .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::tip_color>("tip_color", {.color = true, .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::color_variation>("color_variation",
                                                {.display_range = {0.0f, 1.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::far_flowers>(
            "far_flowers", {.display_range = {0.0f, 0.5f},
                            .shown_when = WHEN_ENABLED,
                            .tooltip = "How much of the distant grass has the color of flowers, "
                                       "so that a meadow stays in bloom where single flowers are no longer drawn"}),
        reflect::field<&Grass::far_flower_color>("far_flower_color", {.color = true, .shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::second_kind>("second_kind", {.shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::third_kind>("third_kind", {.shown_when = WHEN_ENABLED}),
        reflect::field<&Grass::fourth_kind>("fourth_kind", {.shown_when = WHEN_ENABLED}));
}

}
