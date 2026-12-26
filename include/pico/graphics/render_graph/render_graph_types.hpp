#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/texture_format.hpp>
#include <pico/math/types.hpp>

#include <algorithm>
#include <cstdint>
#include <limits>

namespace pico
{

inline constexpr std::uint32_t RG_INVALID_INDEX = std::numeric_limits<std::uint32_t>::max();
inline constexpr std::uint32_t RG_MAX_COLOR_TARGETS = 8;

struct RgTexture
{
    std::uint32_t index = RG_INVALID_INDEX;

    [[nodiscard]] bool valid() const noexcept { return index != RG_INVALID_INDEX; }
    bool operator==(const RgTexture&) const = default;
};

struct RgBuffer
{
    std::uint32_t index = RG_INVALID_INDEX;

    [[nodiscard]] bool valid() const noexcept { return index != RG_INVALID_INDEX; }
    bool operator==(const RgBuffer&) const = default;
};

struct RgPassId
{
    std::uint32_t index = RG_INVALID_INDEX;
    bool operator==(const RgPassId&) const = default;
};

struct RgTextureDesc
{
    const char* name = "Texture";
    Size size;
    TextureFormat format = TextureFormat::RGBA8_UNORM;
    Vec4 clear_value{0.0f, 0.0f, 0.0f, 0.0f};
    std::uint32_t depth = 1;
    std::uint32_t layers = 1;
    std::uint32_t mip_count = 1;
};

[[nodiscard]] inline bool same_texture_layout(const RgTextureDesc& a, const RgTextureDesc& b) noexcept
{
    return a.size == b.size && a.format == b.format && a.clear_value == b.clear_value && a.depth == b.depth &&
           a.layers == b.layers && a.mip_count == b.mip_count;
}

struct RgTextureUsage
{
    bool render_target = false;
    bool storage = false;

    bool operator==(const RgTextureUsage&) const = default;
};

struct RgBufferDesc
{
    const char* name = "Buffer";
    std::uint32_t stride = 4;
    std::uint32_t count = 1;
    bool indirect_args = false;
    bool vertex_buffer = false;
};

enum class RgLoadOp : std::uint8_t
{
    LOAD,
    CLEAR,
    DONT_CARE,
};

enum class RgDrawGroup : std::uint8_t
{
    SCENE,
    INTERFACE,
};

struct RgColorTarget
{
    RgTexture texture;
    RgLoadOp load = RgLoadOp::LOAD;
    Vec4 clear_color{0.0f, 0.0f, 0.0f, 1.0f};
};

struct RgDepthTarget
{
    RgTexture texture;
    RgLoadOp load = RgLoadOp::LOAD;
    float clear_depth = 0.0f;
    bool read_only = false;
};

struct RgLifetime
{
    std::uint32_t first = RG_INVALID_INDEX;
    std::uint32_t last = RG_INVALID_INDEX;

    [[nodiscard]] bool used() const noexcept { return first != RG_INVALID_INDEX; }
};

struct RgMemoryUsage
{
    std::uint64_t transient_requested = 0;
    std::uint64_t transient_allocated = 0;
    std::uint64_t imported = 0;
};

[[nodiscard]] constexpr std::uint64_t byte_size(const RgTextureDesc& desc) noexcept
{
    std::uint64_t texels = 0;
    for (std::uint32_t mip = 0; mip < desc.mip_count; ++mip)
    {
        const auto extent = [mip](std::uint32_t size) { return std::uint64_t{std::max(size >> mip, 1u)}; };
        texels += extent(static_cast<std::uint32_t>(desc.size.width)) *
                  extent(static_cast<std::uint32_t>(desc.size.height)) * extent(desc.depth);
    }
    const std::uint64_t block_texels = texture_block_extent(desc.format) * texture_block_extent(desc.format);
    return texels * desc.layers * texture_bytes_per_block(desc.format) / block_texels;
}

[[nodiscard]] constexpr std::uint64_t byte_size(const RgBufferDesc& desc) noexcept
{
    return std::uint64_t{desc.count} * desc.stride;
}

}
