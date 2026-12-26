#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/texture/texture_asset.hpp>
#include <pico/graphics/texture/texture_layout.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

class File;

struct CookedTexture
{
    TextureLayout layout;
    TextureAsset image;
};

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const TextureAsset& asset, bool always_load_fully = false);
[[nodiscard]] PICO_API Result<TextureAsset> deserialize_texture_asset(std::span<const std::byte> data);

[[nodiscard]] PICO_API Result<TextureLayout> read_texture_layout(const File& file);
[[nodiscard]] PICO_API Result<TextureAsset> read_texture_mips(const File& file, const TextureLayout& layout,
                                                              std::uint32_t first_mip, std::uint32_t mip_count);
[[nodiscard]] PICO_API Result<TextureAsset> read_texture(const File& file, const TextureLayout& layout,
                                                         std::uint32_t first_mip = 0);
[[nodiscard]] PICO_API Result<TextureAsset> read_texture(const File& file);
[[nodiscard]] PICO_API Result<CookedTexture> read_cooked_texture(const File& file);

}
