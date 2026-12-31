#pragma once

#include <algorithm>
#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t MAX_TERRAIN_LAYERS = 32;

class TerrainGround
{
public:
    constexpr TerrainGround() = default;
    explicit constexpr TerrainGround(std::uint32_t bits) noexcept : bits_(bits) {}

    [[nodiscard]] static constexpr TerrainGround of_layer(std::uint32_t layer) noexcept
    {
        return blended(layer, layer, 0);
    }
    [[nodiscard]] static constexpr TerrainGround blended(std::uint32_t base, std::uint32_t overlay,
                                                         std::uint32_t overlay_share) noexcept
    {
        return TerrainGround((base & LAYER_MASK) | (overlay & LAYER_MASK) << OVERLAY_SHIFT |
                             std::min(overlay_share, FULL_SHARE) << SHARE_SHIFT);
    }

    [[nodiscard]] constexpr std::uint32_t base() const noexcept { return bits_ & LAYER_MASK; }
    [[nodiscard]] constexpr std::uint32_t overlay() const noexcept { return bits_ >> OVERLAY_SHIFT & LAYER_MASK; }
    [[nodiscard]] constexpr std::uint32_t overlay_share() const noexcept { return bits_ >> SHARE_SHIFT & FULL_SHARE; }
    [[nodiscard]] constexpr std::uint32_t share_of(std::uint32_t layer) const noexcept
    {
        return (base() == layer ? FULL_SHARE - overlay_share() : 0) + (overlay() == layer ? overlay_share() : 0);
    }
    [[nodiscard]] constexpr bool is_hole() const noexcept { return (bits_ & HOLE_BIT) != 0; }
    [[nodiscard]] constexpr std::uint32_t painted_share() const noexcept { return bits_ >> PAINTED_SHARE_SHIFT; }
    [[nodiscard]] constexpr bool is_painted() const noexcept { return painted_share() > 0; }
    [[nodiscard]] constexpr bool is_fully_painted() const noexcept { return painted_share() == FULL_SHARE; }
    [[nodiscard]] constexpr std::uint32_t painted_layer() const noexcept
    {
        return is_fully_painted() ? strongest_layer() : bits_ >> PAINTED_LAYER_SHIFT & LAYER_MASK;
    }
    [[nodiscard]] constexpr std::uint32_t strongest_layer() const noexcept
    {
        return overlay_share() > FULL_SHARE / 2 ? overlay() : base();
    }
    [[nodiscard]] constexpr std::uint32_t bits() const noexcept { return bits_; }

    [[nodiscard]] constexpr TerrainGround with_hole(bool hole) const noexcept
    {
        return TerrainGround(hole ? bits_ | HOLE_BIT : bits_ & ~HOLE_BIT);
    }
    [[nodiscard]] constexpr TerrainGround with_paint(std::uint32_t layer, std::uint32_t share) const noexcept
    {
        const auto painted = std::min(share, FULL_SHARE);
        const auto kept_layer = painted > 0 && painted < FULL_SHARE ? layer & LAYER_MASK : 0;
        return TerrainGround((bits_ & UNPAINTED_BITS) | kept_layer << PAINTED_LAYER_SHIFT |
                             painted << PAINTED_SHARE_SHIFT);
    }
    [[nodiscard]] constexpr TerrainGround with_paint_of(const TerrainGround& other) const noexcept
    {
        return TerrainGround((bits_ & UNPAINTED_BITS) | (other.bits_ & ~UNPAINTED_BITS));
    }

    constexpr bool operator==(const TerrainGround&) const = default;

    static constexpr std::uint32_t FULL_SHARE = 255;

private:
    static constexpr std::uint32_t LAYER_MASK = MAX_TERRAIN_LAYERS - 1;
    static constexpr std::uint32_t OVERLAY_SHIFT = 5;
    static constexpr std::uint32_t SHARE_SHIFT = 10;
    static constexpr std::uint32_t HOLE_BIT = 1u << 18;
    static constexpr std::uint32_t PAINTED_LAYER_SHIFT = 19;
    static constexpr std::uint32_t PAINTED_SHARE_SHIFT = 24;
    static constexpr std::uint32_t UNPAINTED_BITS = (1u << PAINTED_LAYER_SHIFT) - 1;

    std::uint32_t bits_ = 0;
};

}
