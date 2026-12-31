#pragma once

#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

[[nodiscard]] std::uint32_t pack_grass_color(const Vec3& color) noexcept;

}
