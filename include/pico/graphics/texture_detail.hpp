#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

inline constexpr std::uint32_t ALWAYS_LOADED_TEXTURE_EXTENT = 128;

[[nodiscard]] constexpr std::uint32_t first_always_loaded_mip(std::uint32_t width, std::uint32_t height,
                                                              std::uint32_t mip_count) noexcept
{
    const auto extent = width > height ? width : height;
    std::uint32_t mip = 0;
    while (mip + 1 < mip_count && extent >> mip > ALWAYS_LOADED_TEXTURE_EXTENT)
    {
        ++mip;
    }
    return mip;
}

struct TextureDetail
{
    std::string name;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::optional<float> seen_lod;
    std::uint32_t loaded_mip = 0;
    std::uint32_t needed_mip = 0;
    std::uint64_t loaded_bytes = 0;
    std::uint64_t needed_bytes = 0;
};

struct TextureDetailReport
{
    bool ready = false;
    std::vector<TextureDetail> textures;
};

}
