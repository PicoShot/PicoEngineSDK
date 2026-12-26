#pragma once

#include <pico/assets/package/asset_package.hpp>
#include <pico/assets/package/package_writer.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material_permutation.hpp>
#include <pico/project/project_manifest.hpp>

#include <filesystem>
#include <vector>

namespace pico
{

struct GameDescription
{
    ProjectManifest manifest;
    bool has_code = false;
    std::vector<MaterialPermutation> materials;
};

[[nodiscard]] PICO_API Result<> write_game_package(const FileSystem& files, JobSystem& jobs,
                                                   const AssetCatalog& catalog, const GameDescription& game,
                                                   const std::filesystem::path& destination,
                                                   PackageWriteOptions options = {});
[[nodiscard]] PICO_API Result<GameDescription> read_game_package(const AssetPackage& package);

}
