#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/terrain/terrain_document.hpp>

#include <string_view>

namespace pico
{

class FileSystem;

namespace reflect
{
struct TypeInfo;
}

[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_layer_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_place_rule_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_grass_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_path_settings_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_path_water_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_plant_kind_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_plant_growth_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_plant_colliding_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_noise_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& terrain_erosion_type();
[[nodiscard]] PICO_API Result<TerrainDocument> read_terrain_document(const FileSystem& files,
                                                                     std::string_view virtual_path);
[[nodiscard]] PICO_API Result<> write_terrain_document(FileSystem& files, std::string_view virtual_path,
                                                       const TerrainDocument& document);

}
