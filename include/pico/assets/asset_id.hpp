#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace pico
{
struct AssetId
{
    std::array<std::uint8_t, 16> bytes{};

    auto operator<=>(const AssetId&) const = default;
    [[nodiscard]] PICO_API std::string to_string() const;
    [[nodiscard]] PICO_API static Result<AssetId> generate();
    [[nodiscard]] PICO_API static Result<AssetId> parse(std::string_view text);
};
}
