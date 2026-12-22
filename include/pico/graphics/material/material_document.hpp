#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_reference.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

[[nodiscard]] PICO_API bool is_material_uniform_type(ShaderDataType type) noexcept;

struct MaterialUniformOverride
{
    std::string name;
    ShaderDataType type = ShaderDataType::FLOAT;
    std::array<float, 4> floats{};
    std::int32_t int_value = 0;
    std::uint32_t uint_value = 0;

    [[nodiscard]] PICO_API static std::optional<MaterialUniformOverride> capture(std::string_view name,
                                                                                 ShaderDataType type,
                                                                                 const void* value);
    [[nodiscard]] PICO_API const void* data() const noexcept;

    bool operator==(const MaterialUniformOverride&) const = default;
};

struct MaterialTextureOverride
{
    std::string name;
    AssetReference texture;

    bool operator==(const MaterialTextureOverride&) const = default;
};

struct MaterialSamplerOverride
{
    std::string name;
    SamplerType sampler = SamplerType::LINEAR_WRAP;

    bool operator==(const MaterialSamplerOverride&) const = default;
};

struct MaterialDocument
{
    static constexpr std::uint32_t CURRENT_VERSION = 2;

    AssetReference shader;
    AssetReference parent;
    std::optional<AlphaMode> alpha_mode;
    std::optional<bool> double_sided;
    std::vector<MaterialUniformOverride> uniforms;
    std::vector<MaterialTextureOverride> textures;
    std::vector<MaterialSamplerOverride> samplers;

    PICO_API void set_uniform(MaterialUniformOverride value);
    PICO_API void set_texture(std::string_view name, AssetReference texture);
    PICO_API void set_sampler(std::string_view name, SamplerType sampler);
    PICO_API void reset(std::string_view name);

    [[nodiscard]] PICO_API const MaterialUniformOverride* find_uniform(std::string_view name) const noexcept;
    [[nodiscard]] PICO_API const MaterialTextureOverride* find_texture(std::string_view name) const noexcept;
    [[nodiscard]] PICO_API const MaterialSamplerOverride* find_sampler(std::string_view name) const noexcept;
    [[nodiscard]] PICO_API bool has_property_overrides() const noexcept;
    [[nodiscard]] PICO_API Result<> validate() const;

    bool operator==(const MaterialDocument&) const = default;
};

}
