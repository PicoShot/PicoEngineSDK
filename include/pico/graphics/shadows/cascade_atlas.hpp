#pragma once

#include <pico/core/geometry.hpp>
#include <pico/math/types.hpp>

#include <algorithm>
#include <cstdint>

namespace pico::detail
{

struct CascadeAtlas
{
    std::uint32_t cascade_count = 4;
    std::uint32_t resolution = 2048;

    [[nodiscard]] constexpr std::uint32_t columns() const noexcept { return std::min(cascade_count, 2u); }
    [[nodiscard]] constexpr std::uint32_t rows() const noexcept { return (cascade_count + columns() - 1) / columns(); }
    [[nodiscard]] constexpr Size size() const noexcept
    {
        return {static_cast<int>(columns() * resolution), static_cast<int>(rows() * resolution)};
    }
    [[nodiscard]] Vec4 bounds(std::uint32_t cascade) const noexcept
    {
        const Vec2 share(1.0f / static_cast<float>(columns()), 1.0f / static_cast<float>(rows()));
        return {static_cast<float>(cascade % columns()) * share.x, static_cast<float>(cascade / columns()) * share.y,
                share.x, share.y};
    }
};

}
