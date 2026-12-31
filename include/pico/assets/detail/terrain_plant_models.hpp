#pragma once

#include <pico/terrain/vegetation/terrain_plant_kind.hpp>

#include <span>
#include <vector>

namespace pico
{
class ModelAssets;
}

namespace pico::detail
{

[[nodiscard]] std::vector<TerrainPlantKindAssets> request_plant_models(ModelAssets& models,
                                                                       std::span<const TerrainPlantKind> kinds);
[[nodiscard]] bool are_plant_models_loading(std::span<const TerrainPlantKindAssets> assets);
[[nodiscard]] bool has_new_plant_models(std::span<const TerrainPlantKindAssets> assets);
[[nodiscard]] std::vector<TerrainPlantKindAssets> newest_plant_models(std::span<const TerrainPlantKindAssets> assets);

}
