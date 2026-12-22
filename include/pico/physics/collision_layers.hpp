#pragma once

#include <pico/core/api.hpp>
#include <pico/reflection/describe.hpp>

#include <array>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>

namespace pico
{

inline constexpr std::uint32_t MAX_COLLISION_LAYERS = 32;

struct CollisionLayer
{
    std::uint32_t index = 0;

    bool operator==(const CollisionLayer&) const = default;
};

constexpr auto describe(reflect::TypeTag<CollisionLayer>)
{
    return reflect::type<CollisionLayer>("CollisionLayer", {.display_name = "Layer"},
                                         reflect::field<&CollisionLayer::index>("index"));
}

struct LayerMask
{
    std::uint32_t bits = ~0u;

    [[nodiscard]] static constexpr LayerMask all() noexcept { return {}; }
    [[nodiscard]] static constexpr LayerMask none() noexcept { return {0u}; }
    [[nodiscard]] static constexpr LayerMask only(std::initializer_list<CollisionLayer> layers) noexcept
    {
        auto mask = none();
        for (const auto layer : layers)
        {
            mask.set(layer, true);
        }
        return mask;
    }

    [[nodiscard]] constexpr bool contains(CollisionLayer layer) const noexcept { return (bits & bit(layer)) != 0; }
    constexpr void set(CollisionLayer layer, bool included) noexcept
    {
        bits = included ? bits | bit(layer) : bits & ~bit(layer);
    }

    bool operator==(const LayerMask&) const = default;

private:
    [[nodiscard]] static constexpr std::uint32_t bit(CollisionLayer layer) noexcept
    {
        return layer.index < MAX_COLLISION_LAYERS ? 1u << layer.index : 0u;
    }
};

class PICO_API CollisionLayers
{
public:
    CollisionLayers();

    std::optional<CollisionLayer> add(std::string_view name);
    void define(CollisionLayer layer, std::string_view name);
    void rename(CollisionLayer layer, std::string_view name);
    void remove(CollisionLayer layer);

    [[nodiscard]] bool exists(CollisionLayer layer) const noexcept { return !name(layer).empty(); }
    [[nodiscard]] std::string_view name(CollisionLayer layer) const noexcept;
    [[nodiscard]] std::optional<CollisionLayer> find(std::string_view name) const noexcept;

    void set_collides(CollisionLayer a, CollisionLayer b, bool collides) noexcept;
    void set_collides_with(CollisionLayer layer, LayerMask others) noexcept;
    [[nodiscard]] LayerMask collides_with(CollisionLayer layer) const noexcept;

    bool operator==(const CollisionLayers&) const = default;

private:
    std::array<std::string, MAX_COLLISION_LAYERS> names_;
    std::array<LayerMask, MAX_COLLISION_LAYERS> collides_with_{};
};

}
