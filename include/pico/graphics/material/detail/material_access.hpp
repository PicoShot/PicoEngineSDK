#pragma once

#include <pico/graphics/material/material.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace pico::detail
{

struct ShaderProgram;
class ShaderVariants;

struct MaterialAccess
{
    [[nodiscard]] static ShaderProgram& program(const Material& material) noexcept { return *material.program_; }
    [[nodiscard]] static const std::shared_ptr<ShaderProgram>& program_handle(const Material& material) noexcept
    {
        return material.program_;
    }
    [[nodiscard]] static ShaderVariants& variants(const Material& material) noexcept { return *material.variants_; }
    [[nodiscard]] static std::uint32_t record_offset(const Material& material) noexcept
    {
        return material.record_offset_;
    }
    [[nodiscard]] static std::uint32_t& buffer_index(Material& material) noexcept { return material.buffer_index_; }
    [[nodiscard]] static std::uint32_t& dirty_index(Material& material) noexcept { return material.dirty_index_; }
    [[nodiscard]] static bool resolve_record(Material& material, std::vector<std::byte>& out);
    static bool forget_moved_textures(Material& material, std::uint64_t seen_moves) noexcept;
    [[nodiscard]] static std::uint64_t state_epoch() noexcept;
    [[nodiscard]] static std::uint64_t state_revision(const Material& material) noexcept
    {
        return material.state_revision_;
    }
};

}
