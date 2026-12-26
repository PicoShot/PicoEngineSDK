#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace pico::detail
{

inline constexpr std::uint32_t PACKAGE_MAGIC = 0x4b415050;
inline constexpr std::uint32_t PACKAGE_VERSION = 2;
inline constexpr std::uint64_t PACKAGE_BLOCK_SIZE = 64 * 1024;
inline constexpr std::uint32_t MAX_PACKAGE_INDEX_SIZE = 256 * 1024 * 1024;

struct PackageHeader
{
    std::uint32_t magic = PACKAGE_MAGIC;
    std::uint32_t version = PACKAGE_VERSION;
    std::array<char, 16> engine_build{};
    std::uint64_t index_offset = 0;
    std::uint64_t index_checksum = 0;
    std::uint32_t index_stored_size = 0;
    std::uint32_t index_size = 0;
};
static_assert(sizeof(PackageHeader) == 48 && std::is_trivially_copyable_v<PackageHeader>);

struct PackedBlock
{
    std::uint32_t stored_size = 0;
    std::uint32_t checksum = 0;
};
static_assert(sizeof(PackedBlock) == 8 && std::is_trivially_copyable_v<PackedBlock>);

[[nodiscard]] constexpr std::uint64_t package_block_count(std::uint64_t asset_size) noexcept
{
    return asset_size / PACKAGE_BLOCK_SIZE + (asset_size % PACKAGE_BLOCK_SIZE == 0 ? 0 : 1);
}

[[nodiscard]] constexpr std::size_t package_block_size(std::uint64_t asset_size, std::uint64_t block) noexcept
{
    return static_cast<std::size_t>(std::min(PACKAGE_BLOCK_SIZE, asset_size - block * PACKAGE_BLOCK_SIZE));
}

}
