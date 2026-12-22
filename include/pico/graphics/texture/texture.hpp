#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace pico
{

namespace detail
{
struct GpuTexture;
struct TextureAccess;
}

class PICO_API Texture
{
public:
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    [[nodiscard]] std::string_view name() const noexcept { return name_; }
    [[nodiscard]] std::uint32_t width() const noexcept { return width_; }
    [[nodiscard]] std::uint32_t height() const noexcept { return height_; }
    [[nodiscard]] std::uint32_t mip_count() const noexcept { return mip_count_; }
    [[nodiscard]] TextureFormat format() const noexcept { return format_; }

private:
    friend struct detail::TextureAccess;
    Texture(std::string name, std::uint32_t width, std::uint32_t height, std::uint32_t mip_count, TextureFormat format,
            std::unique_ptr<detail::GpuTexture> gpu);

    std::string name_;
    std::uint32_t width_;
    std::uint32_t height_;
    std::uint32_t mip_count_;
    TextureFormat format_;
    std::unique_ptr<detail::GpuTexture> gpu_;
};

using TextureRef = std::shared_ptr<const Texture>;

}
