#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

struct TextureMipRange
{
    std::uint64_t offset = 0;
    std::uint64_t size = 0;
};

struct TextureLayout
{
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    TextureFormat format = TextureFormat::RGBA8_SRGB;
    std::vector<TextureMipRange> mips;
    std::uint64_t file_stamp = 0;
    bool always_load_fully = false;

    [[nodiscard]] PICO_API std::uint64_t byte_size() const noexcept;
    [[nodiscard]] PICO_API bool can_start_at(std::uint32_t mip) const noexcept;
    [[nodiscard]] PICO_API std::uint32_t smallest_mip_covering(std::uint32_t extent) const noexcept;
};

}
