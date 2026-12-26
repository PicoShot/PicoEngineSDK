#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/texture/texture_source.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace pico
{

namespace detail
{
struct GpuTexture;
struct TextureAccess;
}

struct TextureInfo
{
    std::string name;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::uint32_t mip_count = 1;
    TextureFormat format = TextureFormat::RGBA8_SRGB;
};

class PICO_API Texture
{
public:
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    [[nodiscard]] std::string_view name() const noexcept { return info_.name; }
    [[nodiscard]] std::uint32_t width() const noexcept { return info_.width; }
    [[nodiscard]] std::uint32_t height() const noexcept { return info_.height; }
    [[nodiscard]] std::uint32_t mip_count() const noexcept { return info_.mip_count; }
    [[nodiscard]] TextureFormat format() const noexcept { return info_.format; }

    [[nodiscard]] std::uint32_t first_loaded_mip() const noexcept;
    [[nodiscard]] const TextureSource* source() const noexcept { return source_ ? &*source_ : nullptr; }

private:
    friend struct detail::TextureAccess;
    Texture(TextureInfo info, std::optional<TextureSource> source, std::unique_ptr<detail::GpuTexture> gpu);

    TextureInfo info_;
    std::optional<TextureSource> source_;
    std::unique_ptr<detail::GpuTexture> gpu_;
};

using TextureRef = std::shared_ptr<const Texture>;

}
