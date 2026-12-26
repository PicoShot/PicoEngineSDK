#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/filesystem/file.hpp>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <string_view>

namespace pico
{
namespace detail
{
class PackageArchive;
}

class FileSystem;

class PICO_API AssetPackage
{
public:
    [[nodiscard]] static Result<AssetPackage> open(const std::filesystem::path& path);

    [[nodiscard]] const AssetCatalog& catalog() const noexcept;
    [[nodiscard]] std::uint64_t stored_size(std::size_t entry) const noexcept;

    [[nodiscard]] Result<File> open_file(std::string_view path) const;
    [[nodiscard]] Result<std::string> read_text(std::string_view path) const;
    void mount(FileSystem& files) const;

private:
    explicit AssetPackage(std::shared_ptr<const detail::PackageArchive> archive);

    [[nodiscard]] std::size_t position_of(const AssetEntry& entry) const noexcept;

    std::shared_ptr<const detail::PackageArchive> archive_;
};

}
