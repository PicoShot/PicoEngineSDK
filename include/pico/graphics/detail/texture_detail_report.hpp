#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/texture_detail.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace pico::detail
{

struct TextureShape
{
    std::string name;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::uint32_t mip_count = 1;
    std::uint32_t first_loaded_mip = 0;
    std::uint32_t block_extent = 1;
    std::uint32_t block_bytes = 4;
};

[[nodiscard]] PICO_API bool can_load_less_detail(const TextureShape& texture) noexcept;
[[nodiscard]] PICO_API TextureDetail describe_texture_detail(const TextureShape& texture,
                                                             std::optional<float> seen_lod);

}
