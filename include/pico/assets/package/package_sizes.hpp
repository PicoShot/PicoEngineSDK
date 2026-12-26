#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/core/api.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pico
{

class AssetPackage;

struct PackedKindSize
{
    AssetKind kind{};
    std::size_t count = 0;
    std::uint64_t size = 0;
    std::uint64_t stored_size = 0;
};

[[nodiscard]] PICO_API std::vector<PackedKindSize> package_sizes_by_kind(const AssetPackage& package);

}
