#pragma once

#include <cstdint>
#include <string_view>

namespace pico
{

enum class TextureFormat : std::uint8_t
{
    RGBA8_UNORM,
    RGBA8_SRGB,
    BGRA8_UNORM,
    RG8_UNORM,
    RG16_FLOAT,
    RGBA16_FLOAT,
    RGBA32_FLOAT,
    R16_FLOAT,
    R32_FLOAT,
    D32_FLOAT,
    BC4_UNORM,
    BC5_UNORM,
    BC7_UNORM,
    BC7_SRGB,
    R11G11B10_FLOAT,
    RGB10A2_UNORM,
    R8_UNORM,
    R32_UINT,
    RG32_FLOAT,
    BC6H_UFLOAT,
    D16_UNORM,
    RGBA16_UNORM,
    RG32_UINT,
};

[[nodiscard]] constexpr bool is_block_compressed(TextureFormat format) noexcept
{
    return format == TextureFormat::BC4_UNORM || format == TextureFormat::BC5_UNORM ||
           format == TextureFormat::BC7_UNORM || format == TextureFormat::BC7_SRGB ||
           format == TextureFormat::BC6H_UFLOAT;
}

[[nodiscard]] constexpr std::uint32_t texture_block_extent(TextureFormat format) noexcept
{
    return is_block_compressed(format) ? 4u : 1u;
}

[[nodiscard]] constexpr std::uint32_t texture_bytes_per_block(TextureFormat format) noexcept
{
    switch (format)
    {
    case TextureFormat::RGBA8_UNORM:
    case TextureFormat::RGBA8_SRGB:
    case TextureFormat::BGRA8_UNORM:
    case TextureFormat::RG16_FLOAT:
    case TextureFormat::R32_FLOAT:
    case TextureFormat::R32_UINT:
    case TextureFormat::D32_FLOAT:
    case TextureFormat::R11G11B10_FLOAT:
    case TextureFormat::RGB10A2_UNORM:
        return 4u;
    case TextureFormat::R8_UNORM:
        return 1u;
    case TextureFormat::RG8_UNORM:
    case TextureFormat::R16_FLOAT:
    case TextureFormat::D16_UNORM:
        return 2u;
    case TextureFormat::RGBA16_FLOAT:
    case TextureFormat::RGBA16_UNORM:
    case TextureFormat::RG32_FLOAT:
    case TextureFormat::RG32_UINT:
    case TextureFormat::BC4_UNORM:
        return 8u;
    case TextureFormat::RGBA32_FLOAT:
    case TextureFormat::BC5_UNORM:
    case TextureFormat::BC6H_UFLOAT:
    case TextureFormat::BC7_UNORM:
    case TextureFormat::BC7_SRGB:
        return 16u;
    }
    return 0u;
}

[[nodiscard]] constexpr TextureFormat without_srgb_decoding(TextureFormat format) noexcept
{
    switch (format)
    {
    case TextureFormat::RGBA8_SRGB:
        return TextureFormat::RGBA8_UNORM;
    case TextureFormat::BC7_SRGB:
        return TextureFormat::BC7_UNORM;
    default:
        return format;
    }
}

[[nodiscard]] constexpr std::string_view to_string(TextureFormat format) noexcept
{
    switch (format)
    {
    case TextureFormat::RGBA8_UNORM:
        return "RGBA8_UNORM";
    case TextureFormat::RGBA8_SRGB:
        return "RGBA8_SRGB";
    case TextureFormat::BGRA8_UNORM:
        return "BGRA8_UNORM";
    case TextureFormat::RG8_UNORM:
        return "RG8_UNORM";
    case TextureFormat::R8_UNORM:
        return "R8_UNORM";
    case TextureFormat::RG16_FLOAT:
        return "RG16_FLOAT";
    case TextureFormat::RGBA16_FLOAT:
        return "RGBA16_FLOAT";
    case TextureFormat::RGBA16_UNORM:
        return "RGBA16_UNORM";
    case TextureFormat::RGBA32_FLOAT:
        return "RGBA32_FLOAT";
    case TextureFormat::R11G11B10_FLOAT:
        return "R11G11B10_FLOAT";
    case TextureFormat::RGB10A2_UNORM:
        return "RGB10A2_UNORM";
    case TextureFormat::R16_FLOAT:
        return "R16_FLOAT";
    case TextureFormat::R32_FLOAT:
        return "R32_FLOAT";
    case TextureFormat::R32_UINT:
        return "R32_UINT";
    case TextureFormat::RG32_FLOAT:
        return "RG32_FLOAT";
    case TextureFormat::RG32_UINT:
        return "RG32_UINT";
    case TextureFormat::D32_FLOAT:
        return "D32_FLOAT";
    case TextureFormat::D16_UNORM:
        return "D16_UNORM";
    case TextureFormat::BC4_UNORM:
        return "BC4_UNORM";
    case TextureFormat::BC5_UNORM:
        return "BC5_UNORM";
    case TextureFormat::BC6H_UFLOAT:
        return "BC6H_UFLOAT";
    case TextureFormat::BC7_UNORM:
        return "BC7_UNORM";
    case TextureFormat::BC7_SRGB:
        return "BC7_SRGB";
    }
    return "UNKNOWN";
}

enum class SamplerType : std::uint8_t
{
    LINEAR_CLAMP,
    LINEAR_WRAP,
    POINT_CLAMP,
    POINT_WRAP,
};

inline constexpr std::uint32_t SAMPLER_TYPE_COUNT = 4;
inline constexpr std::uint32_t MAX_TEXTURE_ANISOTROPY = 16;

}
