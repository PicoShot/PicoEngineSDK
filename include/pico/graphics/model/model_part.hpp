#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <compare>
#include <cstdint>
#include <string_view>

namespace pico
{

struct ModelPartId
{
    std::uint64_t value = 0;
    auto operator<=>(const ModelPartId&) const = default;
    [[nodiscard]] explicit operator bool() const noexcept { return value != 0; }
};

enum class ModelPartKind : std::uint8_t
{
    MESH = 1,
    MATERIAL = 2,
    TEXTURE = 3,
    PRIMITIVE = 4,
};

[[nodiscard]] PICO_API ModelPartId authored_part_id(ModelPartKind kind, std::string_view authored_name) noexcept;
[[nodiscard]] PICO_API ModelPartId occurrence_part_id(ModelPartKind kind, ModelPartId source, std::uint32_t occurrence);
[[nodiscard]] PICO_API Result<ModelPartId> parse_model_part_id(std::string_view text);

}
