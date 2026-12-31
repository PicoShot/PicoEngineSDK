#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/terrain/paths/terrain_path.hpp>
#include <pico/terrain/rules/terrain_place_rule.hpp>
#include <pico/terrain/terrain_shape.hpp>
#include <pico/terrain/vegetation/terrain_grass.hpp>
#include <pico/terrain/vegetation/terrain_plant_kind.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

inline constexpr std::string_view TERRAIN_EXTENSION = ".pterrain";

struct TerrainLayer
{
    std::string name = "Ground";
    std::uint32_t slot = 0;
    AssetRef<Material> material;
    AssetRef<PhysicsMaterial> physics_material;
    AssetRef<TextureAsset> height_map;
    float tile_size = 4.0f;
    float blend_sharpness = 0.5f;
    float relief = 0.0f;
    bool project_on_cliffs = false;
    float color_patches = 0.3f;
    float patch_size = 40.0f;
    TerrainGrass grass;
    TerrainPlaceRule rule;

    bool operator==(const TerrainLayer&) const = default;
};

struct TerrainRegionFile
{
    UVec2 place{0};
    AssetId file;

    bool operator==(const TerrainRegionFile&) const = default;
};

struct TerrainDocument
{
    TerrainShape shape;
    std::vector<TerrainLayer> layers;
    std::vector<TerrainPath> paths;
    std::vector<TerrainPlantKind> plant_kinds;
    std::vector<TerrainRegionFile> regions;

    [[nodiscard]] PICO_API Result<> validate() const;
    [[nodiscard]] PICO_API const TerrainLayer* find_layer(std::uint32_t slot) const noexcept;
    [[nodiscard]] PICO_API const TerrainPlantKind* find_plant_kind(std::uint32_t slot) const noexcept;

    bool operator==(const TerrainDocument&) const = default;
};

[[nodiscard]] PICO_API std::optional<std::uint32_t> free_terrain_layer_slot(const std::vector<TerrainLayer>& layers);
[[nodiscard]] PICO_API std::optional<std::uint32_t> free_terrain_plant_slot(const std::vector<TerrainPlantKind>& kinds);

constexpr auto describe(reflect::TypeTag<TerrainLayer>)
{
    using Layer = TerrainLayer;
    return reflect::type<Layer>(
        "TerrainLayer", {.display_name = "Terrain Layer"}, reflect::field<&Layer::name>("name"),
        reflect::field<&Layer::slot>("slot", {.hidden = true}), reflect::field<&Layer::material>("material"),
        reflect::field<&Layer::physics_material>("physics_material"),
        reflect::field<&Layer::tile_size>("tile_size",
                                          {.display_range = {0.1f, 100.0f},
                                           .display_step = 0.1f,
                                           .display_format = "%.1f m",
                                           .tooltip = "How much ground one repeat of the textures covers"}),
        reflect::field<&Layer::height_map>(
            "height_map", {.tooltip = "Optional. Where layers meet, the higher one shows first, like stones in sand. "
                                      "Import the texture as linear"}),
        reflect::field<&Layer::blend_sharpness>(
            "blend_sharpness",
            {.display_range = {0.0f, 1.0f}, .tooltip = "How sharp the border is where the height maps decide"}),
        reflect::field<&Layer::relief>("relief", {.display_range = {0.0f, 0.5f},
                                                  .display_step = 0.005f,
                                                  .display_format = "%.3f m",
                                                  .tooltip = "How deep the height map cuts into the ground near the "
                                                             "camera. 0 keeps it flat and costs nothing"}),
        reflect::field<&Layer::project_on_cliffs>(
            "project_on_cliffs", {.tooltip = "Keeps the textures from stretching on steep ground. Costs more"}),
        reflect::field<&Layer::color_patches>(
            "color_patches", {.display_range = {0.0f, 1.0f},
                              .tooltip = "How much the color of the ground and its grass changes from place to place"}),
        reflect::field<&Layer::patch_size>("patch_size", {.display_range = {5.0f, 300.0f},
                                                          .display_step = 1.0f,
                                                          .display_format = "%.0f m",
                                                          .tooltip = "How large one patch of color is"}),
        reflect::field<&Layer::grass>("grass", {.hidden = true}),
        reflect::field<&Layer::rule>("rule", {.hidden = true}));
}

}
