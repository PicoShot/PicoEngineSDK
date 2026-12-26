#pragma once

#include <pico/assets/package/detail/package_format.hpp>
#include <pico/assets/package/detail/package_index.hpp>
#include <pico/core/result.hpp>
#include <pico/filesystem/file.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace pico::detail
{

struct PackedAsset
{
    std::uint64_t size = 0;
    std::size_t first_block = 0;
};

[[nodiscard]] Result<PackageHeader> read_package_header(const File& file);
[[nodiscard]] std::string_view engine_build_of(const PackageHeader& header) noexcept;

class PackageArchive
{
public:
    [[nodiscard]] static Result<PackageArchive> open(File file, const PackageHeader& header);

    [[nodiscard]] const AssetCatalog& catalog() const noexcept { return index_.catalog; }
    [[nodiscard]] PackedAsset asset(std::size_t entry) const noexcept;
    [[nodiscard]] std::uint64_t stored_size(std::size_t first_block, std::size_t count) const noexcept;

    [[nodiscard]] Result<> read_stored(std::size_t block, std::uint64_t offset, std::span<std::byte> stored) const;
    [[nodiscard]] Result<> decode(std::size_t block, std::span<const std::byte> stored,
                                  std::span<std::byte> bytes) const;
    [[nodiscard]] Result<> check(std::size_t block, std::span<const std::byte> stored) const;

private:
    PackageArchive(File file, const PackageHeader& header, PackageIndex index);

    [[nodiscard]] Result<> locate_blocks();

    File file_;
    PackageHeader header_;
    PackageIndex index_;
    std::vector<std::size_t> first_blocks_;
    std::vector<std::uint64_t> block_offsets_;
};

}
