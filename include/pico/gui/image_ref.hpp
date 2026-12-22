#pragma once

#include <pico/core/api.hpp>

#include <cstdint>

namespace pico
{
class RenderTexture;
class Texture;

namespace gui
{

class PICO_API ImageRef
{
public:
    ImageRef() = default;
    ImageRef(const RenderTexture* texture) noexcept;
    ImageRef(const Texture* texture) noexcept;
    ImageRef(const RenderTexture& texture) noexcept : ImageRef(&texture) {}
    ImageRef(const Texture& texture) noexcept : ImageRef(&texture) {}

    [[nodiscard]] explicit operator bool() const noexcept { return width_ > 0 && height_ > 0; }
    [[nodiscard]] std::uint32_t bindless_index() const noexcept { return bindless_index_; }
    [[nodiscard]] std::uint32_t width() const noexcept { return width_; }
    [[nodiscard]] std::uint32_t height() const noexcept { return height_; }

private:
    std::uint32_t bindless_index_ = 0;
    std::uint32_t width_ = 0;
    std::uint32_t height_ = 0;
};

}
}
