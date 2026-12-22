#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

struct TextureAsset
{
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    TextureFormat format = TextureFormat::RGBA8_SRGB;
    std::vector<std::vector<std::byte>> mips;
};

inline constexpr std::uint32_t TEXTURE_ASSET_BYTES_PER_PIXEL = 4;

[[nodiscard]] constexpr std::uint32_t mip_extent(std::uint32_t extent, std::size_t level) noexcept
{
    return extent >> level > 0 ? extent >> level : 1;
}

[[nodiscard]] constexpr std::size_t texture_mip_row_pitch(TextureFormat format, std::uint32_t width,
                                                          std::size_t level) noexcept
{
    const std::uint32_t w = mip_extent(width, level);
    const std::uint32_t block = texture_block_extent(format);
    const std::size_t blocks_x = (std::size_t{w} + block - 1u) / block;
    return blocks_x * texture_bytes_per_block(format);
}

[[nodiscard]] constexpr std::size_t texture_mip_byte_size(TextureFormat format, std::uint32_t width,
                                                          std::uint32_t height, std::size_t level) noexcept
{
    const std::uint32_t h = mip_extent(height, level);
    const std::uint32_t block = texture_block_extent(format);
    const std::size_t blocks_y = (std::size_t{h} + block - 1u) / block;
    return texture_mip_row_pitch(format, width, level) * blocks_y;
}

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const TextureAsset& asset);
[[nodiscard]] PICO_API Result<TextureAsset> deserialize_texture_asset(std::span<const std::byte> data);

}
