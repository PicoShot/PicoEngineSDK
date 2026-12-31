#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/shader/uniform_setters.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

class PICO_API UniformData : public UniformSetters<UniformData>
{
public:
    explicit UniformData(const ShaderBlock& block);

    const ShaderUniform* set_uniform(StringId id, ShaderDataType type, const void* value);
    void assign(std::span<const std::byte> bytes);
    void write_bytes(std::uint32_t offset, std::span<const std::byte> bytes);

    [[nodiscard]] std::span<const std::byte> bytes() const noexcept { return bytes_; }
    [[nodiscard]] const ShaderBlock& block() const noexcept { return *block_; }
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

private:
    const ShaderBlock* block_;
    std::vector<std::byte> bytes_;
    std::uint64_t revision_ = 0;
};

}
