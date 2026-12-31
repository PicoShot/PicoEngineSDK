#pragma once

#include <pico/terrain/vegetation/terrain_plant_kind.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace pico
{
class Model;
}

namespace pico::detail
{

struct PlantCrown
{
    float radius = 0.0f;
    float bottom = 0.0f;
    float top = 0.0f;
    float shade = 0.0f;

    [[nodiscard]] bool blocks_sky() const noexcept { return shade > 0.0f; }

    bool operator==(const PlantCrown&) const = default;
};

[[nodiscard]] PlantCrown describe_crown(const Model& model, float shade);
[[nodiscard]] std::vector<PlantCrown> crowns_by_slot(std::span<const TerrainPlantKind> kinds,
                                                     std::span<const TerrainPlantKindAssets> assets);

}
