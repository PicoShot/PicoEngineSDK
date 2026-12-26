#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace pico::detail
{

inline constexpr std::uint32_t CUBE_FACES = 6;
inline constexpr std::uint32_t SMALLEST_PICTURE_MIP = 4;
inline constexpr std::uint32_t PICTURE_BLOCK_EXTENT = 4;
inline constexpr std::uint32_t PICTURE_BLOCK_BYTES = 16;

[[nodiscard]] constexpr std::uint32_t picture_mip_count(std::uint32_t size) noexcept
{
    return static_cast<std::uint32_t>(std::bit_width(std::max(size / SMALLEST_PICTURE_MIP, 1u)));
}

[[nodiscard]] constexpr std::uint32_t picture_blocks_across(std::uint32_t size, std::uint32_t mip) noexcept
{
    return std::max(size >> mip, PICTURE_BLOCK_EXTENT) / PICTURE_BLOCK_EXTENT;
}

[[nodiscard]] constexpr std::uint32_t picture_blocks_before(std::uint32_t size, std::uint32_t mip) noexcept
{
    std::uint32_t blocks = 0;
    for (std::uint32_t finer = 0; finer < mip; ++finer)
    {
        const auto across = picture_blocks_across(size, finer);
        blocks += across * across * CUBE_FACES;
    }
    return blocks;
}

[[nodiscard]] constexpr std::size_t picture_byte_size(std::uint32_t size) noexcept
{
    return std::size_t{picture_blocks_before(size, picture_mip_count(size))} * PICTURE_BLOCK_BYTES;
}

}
