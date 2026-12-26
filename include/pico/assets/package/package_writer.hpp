#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <cstdint>
#include <filesystem>
#include <functional>
#include <stop_token>
#include <string>
#include <vector>

namespace pico
{

class FileSystem;
class JobSystem;

struct GeneratedFile
{
    std::string path;
    std::string text;
};

struct PackageWriteOptions
{
    std::vector<GeneratedFile> generated_files{};
    std::function<void(std::uint64_t written, std::uint64_t total)> on_progress{};
    std::stop_token stop{};
};

[[nodiscard]] PICO_API Result<> write_package(const FileSystem& files, JobSystem& jobs, const AssetCatalog& catalog,
                                              const std::filesystem::path& destination,
                                              const PackageWriteOptions& options = {});

}
