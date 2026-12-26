#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace pico::detail
{

inline constexpr std::size_t CUBEMAP_SIDES = 6;
inline constexpr Vec4 WHOLE_IMAGE{0.0f, 0.0f, 1.0f, 1.0f};

using CubemapAreas = std::array<Vec4, CUBEMAP_SIDES>;

[[nodiscard]] PICO_API std::optional<CubemapAreas> find_cubemap_areas(std::uint32_t width,
                                                                      std::uint32_t height) noexcept;

}
