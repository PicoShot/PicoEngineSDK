#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_catalog.hpp>
#include <pico/filesystem/file_system.hpp>

namespace pico
{
[[nodiscard]] PICO_API Result<> write_package(const FileSystem& files, const AssetCatalog& catalog,
                                              const std::filesystem::path& destination);
[[nodiscard]] PICO_API Result<AssetCatalog> mount_package(FileSystem& files, std::string_view path);
}
