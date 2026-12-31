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
    [[nodiscard]] static ShaderFeatureMask features(const Material& material) noexcept { return material.features_; }
    static void refresh_variant(Material& material) { material.refresh_variant(); }
    [[nodiscard]] static ShaderVariants& variants(const Material& material) noexcept { return *material.variants_; }
    [[nodiscard]] static std::uint32_t record_offset(const Material& material) noexcept
    {
        return material.record_offset_;
    }
    [[nodiscard]] static std::uint32_t& dirty_index(Material& material) noexcept { return material.dirty_index_; }
    [[nodiscard]] static std::vector<TextureUse>& texture_uses(Material& material) noexcept
    {
        return material.texture_uses_;
    }
    [[nodiscard]] static bool resolve_record(Material& material, std::vector<std::byte>& out,
                                             std::vector<std::uint32_t>& texture_slots);
    static void forget_upload(Material& material) noexcept { material.uploaded_revision_ = UINT64_MAX; }
    [[nodiscard]] static std::uint64_t state_epoch() noexcept;
    [[nodiscard]] static std::uint64_t state_revision(const Material& material) noexcept
    {
        return material.state_revision_;
    }
};

}
