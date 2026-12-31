#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr std::int32_t MAX_BLADES_PER_BUNCH = 4;

struct TerrainGrassKind
{
    bool enabled = false;
    float share = 0.15f;
    float patchiness = 0.5f;
    float height = 0.7f;
    float height_variation = 0.35f;
    float width = 0.008f;
    std::int32_t blades_per_bunch = 1;
    float lean = 0.25f;
    float flexibility = 0.6f;
    Vec3 root_color{0.08f, 0.11f, 0.03f};
    Vec3 tip_color{0.36f, 0.36f, 0.14f};
    float color_variation = 0.25f;
    float seed_length = 0.25f;
    float seed_width = 0.018f;
    Vec3 seed_color{0.42f, 0.32f, 0.17f};

    [[nodiscard]] constexpr bool is_valid() const noexcept { return height > 0.0f; }

    bool operator==(const TerrainGrassKind&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainGrassKind>)
{
    using Kind = TerrainGrassKind;
    constexpr auto WHEN_ENABLED = reflect::when("enabled");
    return reflect::type<Kind>(
        "TerrainGrassKind", {.display_name = "Grass Kind"},
        reflect::field<&Kind::enabled>(
            "enabled",
            {.display_name = "Mix In", .tooltip = "Grows another kind of blade between the grass of this layer"}),
        reflect::field<&Kind::share>("share", {.display_range = {0.0f, 1.0f},
                                               .shown_when = WHEN_ENABLED,
                                               .tooltip = "How many of all blades are of this kind"}),
        reflect::field<&Kind::patchiness>("patchiness",
                                          {.display_range = {0.0f, 1.0f},
                                           .shown_when = WHEN_ENABLED,
                                           .tooltip = "0 spreads this kind evenly, 1 grows it in patches only"}),
        reflect::field<&Kind::height>("height", {.display_range = {0.02f, 3.0f},
                                                 .display_step = 0.01f,
                                                 .display_format = "%.2f m",
                                                 .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::height_variation>("height_variation",
                                                {.display_range = {0.0f, 1.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::width>("width", {.display_range = {0.002f, 0.3f},
                                               .display_step = 0.001f,
                                               .display_format = "%.3f m",
                                               .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::blades_per_bunch>("blades_per_bunch",
                                                {.display_range = {1.0f, static_cast<float>(MAX_BLADES_PER_BUNCH)},
                                                 .shown_when = WHEN_ENABLED,
                                                 .tooltip = "Thin blades that grow from one root near the camera. "
                                                            "Stalks with seeds always grow alone"}),
        reflect::field<&Kind::lean>("lean", {.display_range = {0.0f, 1.0f},
                                             .shown_when = WHEN_ENABLED,
                                             .tooltip = "How far the blades hang over without wind"}),
        reflect::field<&Kind::flexibility>("flexibility", {.display_range = {0.0f, 1.0f},
                                                           .shown_when = WHEN_ENABLED,
                                                           .tooltip = "How far the wind bends the blades"}),
        reflect::field<&Kind::root_color>("root_color", {.color = true, .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::tip_color>("tip_color", {.color = true, .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::color_variation>("color_variation",
                                               {.display_range = {0.0f, 1.0f}, .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::seed_length>("seed_length",
                                           {.display_range = {0.0f, 0.8f},
                                            .shown_when = WHEN_ENABLED,
                                            .tooltip = "Part of the blade that carries seeds. 0 grows plain blades"}),
        reflect::field<&Kind::seed_width>("seed_width", {.display_range = {0.002f, 0.3f},
                                                         .display_step = 0.001f,
                                                         .display_format = "%.3f m",
                                                         .shown_when = WHEN_ENABLED}),
        reflect::field<&Kind::seed_color>("seed_color", {.color = true, .shown_when = WHEN_ENABLED}));
}

}
