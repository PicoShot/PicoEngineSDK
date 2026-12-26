#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/physics/physics_material.hpp>

#include <string_view>

namespace pico
{

class FileSystem;

namespace reflect
{
struct TypeInfo;
}

[[nodiscard]] PICO_API const reflect::TypeInfo& physics_material_type();
[[nodiscard]] PICO_API Result<PhysicsMaterial> read_physics_material(const FileSystem& files,
                                                                     std::string_view virtual_path);
[[nodiscard]] PICO_API Result<> write_physics_material(FileSystem& files, std::string_view virtual_path,
                                                       const PhysicsMaterial& material);

}
