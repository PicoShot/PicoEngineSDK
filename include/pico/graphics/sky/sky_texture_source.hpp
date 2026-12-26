#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/graphics/sky/cubemap_layout.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/texture/texture.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace pico
{

struct SkyTextureRequest
{
    SkyMode mode = SkyMode::NONE;
    std::array<AssetId, detail::CUBEMAP_SIDES> textures{};
    std::size_t count = 0;

    [[nodiscard]] std::span<const AssetId> wanted() const noexcept { return std::span(textures).first(count); }

    bool operator==(const SkyTextureRequest&) const = default;
};

struct SkyTextures
{
    std::array<TextureRef, detail::CUBEMAP_SIDES> textures{};
    std::size_t count = 0;
    std::uint64_t revision = 0;
    bool is_loading = false;

    [[nodiscard]] std::span<const TextureRef> loaded() const noexcept { return std::span(textures).first(count); }
};

class SkyTextureSource
{
public:
    virtual ~SkyTextureSource() = default;

    [[nodiscard]] virtual SkyTextures find(const SkyTextureRequest& request) = 0;
};

[[nodiscard]] PICO_API SkyTextureRequest textures_of(const Sky& sky) noexcept;

}
