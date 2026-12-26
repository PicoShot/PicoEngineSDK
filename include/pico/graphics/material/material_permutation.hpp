#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/material/material_document.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>

#include <compare>
#include <span>
#include <string>
#include <vector>

namespace pico
{

class JsonValue;
class JsonWriter;

struct MaterialPermutation
{
    std::string shader;
    std::vector<std::string> features;
    AlphaMode alpha_mode = AlphaMode::OPAQUE;
    bool double_sided = false;

    auto operator<=>(const MaterialPermutation&) const = default;
};

[[nodiscard]] PICO_API MaterialPermutation find_permutation(std::string shader, const ShaderReflection& reflection,
                                                            std::span<const MaterialDocument> parents_first);

PICO_API void write_permutations(JsonWriter& json, std::string_view name,
                                 std::span<const MaterialPermutation> permutations);
[[nodiscard]] PICO_API Result<std::vector<MaterialPermutation>> read_permutations(const JsonValue& json);

}
