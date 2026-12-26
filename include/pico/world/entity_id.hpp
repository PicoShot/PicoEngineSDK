#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

namespace pico
{

struct EntityId
{
    std::uint64_t value = 0;

    auto operator<=>(const EntityId&) const = default;
    [[nodiscard]] explicit operator bool() const noexcept { return value != 0; }

    [[nodiscard]] PICO_API std::string to_string() const;
    [[nodiscard]] PICO_API static EntityId generate();
    [[nodiscard]] PICO_API static EntityId derive(EntityId instance, EntityId source) noexcept;
    [[nodiscard]] PICO_API static Result<EntityId> parse(std::string_view text);
};

}
