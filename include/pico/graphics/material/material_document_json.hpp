#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/filesystem/file_system.hpp>
#include <pico/graphics/material/material_document.hpp>

#include <string>
#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API Result<std::string> encode_material_document(const MaterialDocument& document);
[[nodiscard]] PICO_API Result<MaterialDocument> decode_material_document(std::string_view json);

[[nodiscard]] PICO_API Result<MaterialDocument> read_material_document(const FileSystem& files,
                                                                       std::string_view virtual_path);
[[nodiscard]] PICO_API Result<> write_material_document(FileSystem& files, std::string_view virtual_path,
                                                        const MaterialDocument& document);

}
