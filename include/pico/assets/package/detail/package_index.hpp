#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/package/detail/package_format.hpp>
#include <pico/core/result.hpp>

#include <cstddef>
#include <span>
#include <vector>

namespace pico::detail
{

struct PackageIndex
{
    AssetCatalog catalog;
    std::vector<PackedBlock> blocks;
};

[[nodiscard]] std::vector<std::byte> encode_package_index(const PackageIndex& index);
[[nodiscard]] Result<PackageIndex> decode_package_index(std::span<const std::byte> bytes);

}
