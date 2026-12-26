#pragma once

#include <pico/core/api.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace pico
{

using RenderLayerMask = std::uint32_t;

inline constexpr std::uint32_t RENDER_LAYER_COUNT = 32;
inline constexpr std::uint32_t RESERVED_RENDER_LAYER_COUNT = 4;
inline constexpr std::uint32_t GAME_RENDER_LAYER_COUNT = RENDER_LAYER_COUNT - RESERVED_RENDER_LAYER_COUNT;
inline constexpr RenderLayerMask ALL_GAME_LAYERS = (RenderLayerMask{1} << GAME_RENDER_LAYER_COUNT) - 1u;

struct RenderLayer
{
    std::uint32_t index = 0;

    [[nodiscard]] constexpr RenderLayerMask mask() const noexcept
    {
        return index < RENDER_LAYER_COUNT ? RenderLayerMask{1} << index : RenderLayerMask{0};
    }

    bool operator==(const RenderLayer&) const = default;
};

[[nodiscard]] constexpr bool shares_render_layer(RenderLayerMask first, RenderLayerMask second) noexcept
{
    return (first & second) != 0;
}

class PICO_API RenderLayers
{
public:
    RenderLayers();

    std::optional<RenderLayer> add(std::string_view name);
    void define(RenderLayer layer, std::string_view name);
    void rename(RenderLayer layer, std::string_view name);
    void remove(RenderLayer layer);

    [[nodiscard]] bool exists(RenderLayer layer) const noexcept { return !name(layer).empty(); }
    [[nodiscard]] std::string_view name(RenderLayer layer) const noexcept;
    [[nodiscard]] std::optional<RenderLayer> find(std::string_view name) const noexcept;

    bool operator==(const RenderLayers&) const = default;

private:
    std::array<std::string, GAME_RENDER_LAYER_COUNT> names_;
};

}
