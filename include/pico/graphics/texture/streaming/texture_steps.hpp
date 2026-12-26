#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/texture/texture_layout.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

struct TextureStep
{
    std::uint32_t first_mip = 0;
    std::uint64_t bytes = 0;
};

[[nodiscard]] PICO_API std::vector<TextureStep> make_texture_steps(const TextureLayout& layout);
[[nodiscard]] PICO_API std::size_t find_step_within(const TextureLayout& layout, std::span<const TextureStep> steps,
                                                    TextureSize maximum_size) noexcept;
[[nodiscard]] PICO_API std::size_t find_texture_step(std::span<const TextureStep> steps, std::uint32_t mip) noexcept;

}
