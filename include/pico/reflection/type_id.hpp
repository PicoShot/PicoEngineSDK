#pragma once

#include <pico/core/hash.hpp>

#include <cstddef>
#include <cstdint>
#include <source_location>
#include <string_view>

namespace pico::reflect
{

struct TypeId
{
    std::uint64_t value = 0;

    bool operator==(const TypeId&) const = default;
};

[[nodiscard]] constexpr TypeId type_id_from_name(std::string_view name) noexcept
{
    return {static_cast<std::uint64_t>(hash_id(name))};
}

template <class T> [[nodiscard]] constexpr TypeId native_type_id() noexcept
{
    return type_id_from_name(std::source_location::current().function_name());
}

struct TypeIdHash
{
    [[nodiscard]] std::size_t operator()(TypeId id) const noexcept { return static_cast<std::size_t>(id.value); }
};

}
