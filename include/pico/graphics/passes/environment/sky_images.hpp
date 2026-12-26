#pragma once

#include <pico/graphics/sky/cubemap_layout.hpp>
#include <pico/graphics/sky/sky_texture_source.hpp>

#include <array>
#include <cstdint>
#include <optional>

namespace pico::detail
{

struct SkyImages
{
    std::array<std::uint32_t, CUBEMAP_SIDES> textures{};
    CubemapAreas areas{};
    std::array<std::uint32_t, CUBEMAP_SIDES> first_mips{};
    std::uint64_t revision = 0;

    bool operator==(const SkyImages&) const = default;
};

[[nodiscard]] std::optional<SkyImages> make_sky_images(SkyMode mode, const SkyTextures& textures);

}
