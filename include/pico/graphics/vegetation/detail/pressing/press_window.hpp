#pragma once

#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

struct PressWindow
{
    static constexpr std::uint32_t TEXELS = 512;
    static constexpr float METRES_PER_TEXEL = 0.125f;
    static constexpr float EXTENT = static_cast<float>(TEXELS) * METRES_PER_TEXEL;

    IVec2 first_texel{0};
    float base_height = 0.0f;

    [[nodiscard]] static PressWindow around(const Vec3& viewer) noexcept;

    [[nodiscard]] Vec2 center() const noexcept;
    [[nodiscard]] Vec4 packed() const noexcept;
};

}
