#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/graphics/shader/surface_pass.hpp>
#include <pico/graphics/texture/builtin_texture.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

enum class ShaderStage : std::uint8_t
{
    VERTEX,
    FRAGMENT,
    COMPUTE,
};

enum class ShaderDataType : std::uint8_t
{
    FLOAT,
    FLOAT2,
    FLOAT3,
    FLOAT4,
    INT,
    INT2,
    INT3,
    INT4,
    UINT,
    UINT2,
    UINT3,
    UINT4,
    FLOAT3X3,
    FLOAT4X4,
};

enum class ShaderResourceType : std::uint8_t
{
    TEXTURE,
    RW_TEXTURE,
    BUFFER,
    RW_BUFFER,
    BYTE_BUFFER,
    SAMPLER,
};

enum class ShaderSpace : std::uint8_t
{
    FRAME = 0,
    PASS = 1,
    DRAW = 2,
    TEXTURES = 3,
};

inline constexpr std::uint32_t SHADER_SPACE_COUNT = 4;
inline constexpr std::uint32_t CUBEMAP_TABLE_REGISTER_SPACE = 4;
inline constexpr std::string_view CUBEMAP_TABLE_NAME = "pico_cubemaps";
inline constexpr std::uint32_t MAX_PUSH_CONSTANT_BYTES = 128;
inline constexpr std::uint32_t MAX_SHADER_FEATURES = 6;

struct ShaderSlot
{
    std::uint32_t d3d12 = 0;
    std::uint32_t vulkan = 0;
    bool operator==(const ShaderSlot&) const = default;
};

enum class ShaderTextureUsage : std::uint8_t
{
    ANY,
    COLOR,
    LINEAR,
    NORMAL,
    OCCLUSION,
};

struct ShaderPropertyPresentation
{
    std::string display_name;
    std::string group;
    std::string tooltip;
    bool hidden = false;
    bool operator==(const ShaderPropertyPresentation&) const = default;
};

struct ShaderUniformHints
{
    bool color = false;
    bool hdr = false;
    bool toggle = false;
    bool has_range = false;
    float range_min = 0.0f;
    float range_max = 0.0f;
    std::vector<std::string> enum_labels;
    bool operator==(const ShaderUniformHints&) const = default;
};

struct ShaderUniformMotion
{
    float metres = 0.0f;
    float sway = 0.0f;

    [[nodiscard]] bool moves_surface() const noexcept { return metres > 0.0f || sway > 0.0f; }
    bool operator==(const ShaderUniformMotion&) const = default;
};

using ShaderFeatureMask = std::uint32_t;

struct ShaderUniform
{
    std::string name;
    StringId id{};
    ShaderDataType type = ShaderDataType::FLOAT;
    std::uint32_t offset = 0;
    std::uint32_t size = 0;
    std::uint32_t array_count = 0;
    std::uint32_t array_stride = 0;
    ShaderUniformHints hints;
    ShaderUniformMotion motion;
    ShaderPropertyPresentation presentation;
    std::string feature;
    ShaderFeatureMask feature_mask = 0;
    bool operator==(const ShaderUniform&) const = default;
};

struct ShaderResource
{
    std::string name;
    StringId id{};
    ShaderResourceType type = ShaderResourceType::TEXTURE;
    ShaderSlot slot;
    std::uint32_t array_count = 1;
    std::uint32_t offset = 0;
    BuiltinTexture default_texture = BuiltinTexture::WHITE;
    ShaderTextureUsage texture_usage = ShaderTextureUsage::ANY;
    std::uint32_t element_stride = 0;
    ShaderPropertyPresentation presentation;
    std::string feature;
    ShaderFeatureMask feature_mask = 0;
    bool operator==(const ShaderResource&) const = default;
};

struct ShaderBlock
{
    std::string name;
    ShaderSpace space = ShaderSpace::FRAME;
    std::uint32_t uniform_size = 0;
    ShaderSlot constant_buffer;
    std::vector<ShaderUniform> uniforms;
    std::vector<ShaderResource> resources;
    std::vector<StringId> uniform_ids;
    std::vector<StringId> resource_ids;
    std::vector<std::byte> defaults;

    PICO_API void add(ShaderUniform uniform);
    PICO_API void add(ShaderResource resource);
    [[nodiscard]] PICO_API const ShaderUniform* find_uniform(StringId id) const noexcept;
    [[nodiscard]] PICO_API const ShaderResource* find_resource(StringId id) const noexcept;
    [[nodiscard]] PICO_API std::string describe_unknown(StringId id) const;
    bool operator==(const ShaderBlock&) const = default;
};

enum class MaterialSurfaceLayout : std::uint8_t
{
    MESH,
    PBR,
};

struct ShaderReflection
{
    std::vector<ShaderBlock> blocks;
    std::optional<ShaderBlock> material;
    MaterialSurfaceLayout material_surface = MaterialSurfaceLayout::MESH;
    std::optional<SurfaceTraits> surface;
    std::vector<std::string> features;
    bool texture_table = false;

    PICO_API void declare_features(std::vector<std::string> names);
    [[nodiscard]] PICO_API const ShaderBlock* find_block(ShaderSpace space) const noexcept;
    [[nodiscard]] std::uint32_t variant_count() const noexcept { return 1u << features.size(); }
    [[nodiscard]] ShaderFeatureMask all_features() const noexcept { return variant_count() - 1; }
    [[nodiscard]] PICO_API std::optional<ShaderFeatureMask> feature_bit(std::string_view feature) const noexcept;
    [[nodiscard]] PICO_API std::string feature_label(ShaderFeatureMask enabled) const;
    bool operator==(const ShaderReflection&) const = default;
};

[[nodiscard]] PICO_API std::string_view to_string(ShaderStage stage) noexcept;
[[nodiscard]] PICO_API std::string_view to_string(ShaderDataType type) noexcept;
[[nodiscard]] PICO_API std::string_view to_string(ShaderTextureUsage usage) noexcept;
[[nodiscard]] PICO_API std::string_view to_string(MaterialSurfaceLayout layout) noexcept;
[[nodiscard]] PICO_API std::optional<ShaderTextureUsage> shader_texture_usage_from_name(std::string_view name) noexcept;
[[nodiscard]] PICO_API std::string_view block_name(ShaderSpace space) noexcept;

}
