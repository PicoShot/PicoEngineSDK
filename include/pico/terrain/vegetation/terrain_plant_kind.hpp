#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/terrain/rules/terrain_place_rule.hpp>
#include <pico/terrain/vegetation/terrain_plant_colliding.hpp>
#include <pico/terrain/vegetation/terrain_plant_growth.hpp>

#include <cstdint>
#include <memory>
#include <string>

namespace pico
{

class ModelSlot;

inline constexpr std::uint32_t MAX_TERRAIN_PLANT_KINDS = 256;

struct TerrainPlantKind
{
    std::string name = "Plant";
    std::uint32_t slot = 0;
    AssetRef<Model> model;
    float model_distance = 120.0f;
    float visible_distance = 1000.0f;
    bool cast_shadows = true;
    float sky_shade = 0.9f;
    float color_variation = 0.35f;
    TerrainPlantGrowth growth;
    TerrainPlaceRule rule;
    TerrainPlantColliding collision;

    bool operator==(const TerrainPlantKind&) const = default;
};

struct TerrainPlantKindAssets
{
    std::shared_ptr<const Model> model;
    std::shared_ptr<const ModelSlot> asset;

    bool operator==(const TerrainPlantKindAssets&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainPlantKind>)
{
    using Kind = TerrainPlantKind;
    return reflect::type<Kind>(
        "TerrainPlantKind", {.display_name = "Plant"}, reflect::field<&Kind::name>("name"),
        reflect::field<&Kind::slot>("slot", {.hidden = true}), reflect::field<&Kind::model>("model"),
        reflect::field<&Kind::model_distance>(
            "model_distance", {.display_range = {10.0f, 2000.0f},
                               .display_step = 5.0f,
                               .display_format = "%.0f m",
                               .tooltip = "Farther plants are drawn as a flat picture of the model, which is much "
                                          "faster"}),
        reflect::field<&Kind::visible_distance>("visible_distance",
                                                {.display_range = {10.0f, 4000.0f},
                                                 .display_step = 5.0f,
                                                 .display_format = "%.0f m",
                                                 .tooltip = "Plants farther from the camera are not drawn"}),
        reflect::field<&Kind::cast_shadows>("cast_shadows"),
        reflect::field<&Kind::sky_shade>("sky_shade", {.display_range = {0.0f, 1.0f},
                                                       .tooltip = "How much light from the sky the crown takes away "
                                                                  "from everything below it"}),
        reflect::field<&Kind::color_variation>(
            "color_variation", {.display_range = {0.0f, 1.0f},
                                .tooltip = "How much the leaves of one plant differ in color from the next"}),
        reflect::field<&Kind::growth>("growth", {.hidden = true}),
        reflect::field<&Kind::rule>("rule", {.hidden = true}),
        reflect::field<&Kind::collision>("collision", {.hidden = true}));
}

}
