#pragma once

#include <pico/terrain/terrain_shape.hpp>
#include <pico/terrain/vegetation/terrain_plant_kind.hpp>

#include <cstdint>
#include <map>
#include <memory>

namespace pico::detail
{

struct PlantCard;

enum class PlantLook : std::uint8_t
{
    MODEL,
    CARD,
};

struct PlantRange
{
    float model_distance = 0.0f;
    float visible_distance = 0.0f;
    float color_variation = 0.0f;
    bool casts_shadows = true;
};

struct PlantForm
{
    std::shared_ptr<const Model> model;
    std::shared_ptr<const PlantCard> card;
    float nearest_distance = 0.0f;
    float solid_distance = 0.0f;
    float farthest_distance = 0.0f;
    float farthest_spread = 0.0f;
    float color_variation = 0.0f;
    bool casts_shadows = true;
    bool becomes_card = false;
    float reach = 0.0f;
    std::uint32_t cell_level = 0;
    float cell_size = 0.0f;

    bool operator==(const PlantForm&) const = default;
};

using PlantForms = std::map<std::uint32_t, PlantForm>;

[[nodiscard]] constexpr std::uint32_t plant_form_id(std::uint32_t kind, PlantLook look) noexcept
{
    return kind * 2u + static_cast<std::uint32_t>(look);
}

[[nodiscard]] constexpr std::uint32_t plant_form_kind(std::uint32_t form_id) noexcept
{
    return form_id / 2u;
}

[[nodiscard]] PlantRange plant_range(const TerrainPlantKind& kind, float distance_scale) noexcept;
[[nodiscard]] PlantForm describe_plant_model(const TerrainShape& shape, const PlantRange& range,
                                             std::shared_ptr<const Model> model);
[[nodiscard]] PlantForm describe_plant_without_card(const TerrainShape& shape, const PlantRange& range,
                                                    std::shared_ptr<const Model> model);
[[nodiscard]] PlantForm describe_plant_card(const TerrainShape& shape, const PlantRange& range,
                                            std::shared_ptr<const Model> model, std::shared_ptr<const PlantCard> card);

}
