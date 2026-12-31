#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/shader/uniform_data.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace pico::detail
{

class PICO_API MaterialValues
{
public:
    MaterialValues(const ShaderBlock& block, const MaterialValues* parent);

    const ShaderUniform* set_uniform(StringId id, ShaderDataType type, const void* value);
    [[nodiscard]] bool get_uniform(StringId id, ShaderDataType type, void* out) const noexcept;
    bool set_texture(StringId id, TextureRef texture);
    bool set_sampler(StringId id, SamplerType sampler);
    void reset(StringId id);
    void copy_overrides_from(const MaterialValues& previous);
    [[nodiscard]] bool overrides(StringId id) const noexcept;
    [[nodiscard]] std::size_t find_resource(StringId id) const noexcept;

    void resolve_uniforms(std::span<std::byte> out) const;
    [[nodiscard]] std::span<const std::byte> resolved_uniform(std::size_t index) const noexcept;
    [[nodiscard]] const TextureRef& texture(std::size_t index) const noexcept;
    [[nodiscard]] SamplerType sampler(std::size_t index) const noexcept;

    [[nodiscard]] std::uint64_t revision() const noexcept;
    [[nodiscard]] const ShaderBlock& block() const noexcept { return block_; }

private:
    [[nodiscard]] std::size_t resource_index(StringId id, bool sampler) const noexcept;

    const ShaderBlock& block_;
    const MaterialValues* parent_;
    UniformData own_;
    std::vector<std::uint8_t> overridden_;
    std::vector<TextureRef> textures_;
    std::vector<std::optional<SamplerType>> samplers_;
    std::uint64_t own_revision_ = 0;
};

}
