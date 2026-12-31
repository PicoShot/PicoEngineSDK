#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace pico
{

struct ShaderEntryPoint
{
    ShaderStage stage = ShaderStage::VERTEX;
    std::string name;
    std::vector<std::byte> dxil;
    std::vector<std::byte> spirv;
};

struct ShaderVariantCode
{
    std::vector<ShaderEntryPoint> entry_points;
};

struct SurfacePassShader
{
    SurfacePass pass = SurfacePass::DEPTH;
    ShaderVariantCode code;
    ShaderReflection reflection;
};

struct ShaderAsset
{
    std::vector<ShaderVariantCode> variants;
    std::optional<ShaderVariantCode> debug_views;
    ShaderReflection reflection;
    std::vector<SurfacePassShader> surface_passes;

    [[nodiscard]] PICO_API bool has_stage(ShaderStage stage) const noexcept;
    [[nodiscard]] const ShaderVariantCode& variant(ShaderFeatureMask features) const noexcept
    {
        return variants[features];
    }
};

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const ShaderAsset& asset);
[[nodiscard]] PICO_API Result<ShaderAsset> deserialize_shader_asset(std::span<const std::byte> data);

}
