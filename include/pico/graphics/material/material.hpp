#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/shader/uniform_setters.hpp>
#include <pico/graphics/texture/texture.hpp>
#include <pico/graphics/texture_format.hpp>

#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

enum class AlphaMode : std::uint8_t
{
    OPAQUE = 0,
    MASK = 1,
    DITHERED = 2,
    BLEND = 3,
};

[[nodiscard]] constexpr std::string_view to_string(AlphaMode mode) noexcept
{
    switch (mode)
    {
    case AlphaMode::OPAQUE:
        return "Opaque";
    case AlphaMode::MASK:
        return "Mask";
    case AlphaMode::DITHERED:
        return "Dithered";
    case AlphaMode::BLEND:
        return "Blend";
    }
    return "Opaque";
}

class Material;
class MaterialLibrary;
class TextureLibrary;
using MaterialRef = std::shared_ptr<Material>;

namespace detail
{
class MaterialBuffer;
class MaterialRebinder;
class MaterialValues;
struct MaterialAccess;
struct ShaderProgram;
class ShaderVariants;
}

class PICO_API Material : public UniformSetters<Material>
{
public:
    ~Material();

    Material(const Material&) = delete;
    Material& operator=(const Material&) = delete;

    const ShaderUniform* set_uniform(std::string_view name, ShaderDataType type, const void* value);
    [[nodiscard]] bool get_uniform(std::string_view name, ShaderDataType type, void* out) const noexcept;
    void set_texture(std::string_view name, TextureRef texture);
    void set_sampler(std::string_view name, SamplerType sampler);
    void reset(std::string_view name);
    [[nodiscard]] bool overrides(std::string_view name) const noexcept;
    [[nodiscard]] TextureRef texture(std::string_view name) const noexcept;
    [[nodiscard]] std::optional<SamplerType> sampler(std::string_view name) const noexcept;

    void set_alpha_mode(AlphaMode mode);
    void reset_alpha_mode();
    [[nodiscard]] AlphaMode alpha_mode() const noexcept;
    [[nodiscard]] bool overrides_alpha_mode() const noexcept { return alpha_mode_.has_value(); }

    void set_double_sided(bool double_sided);
    void reset_double_sided();
    [[nodiscard]] bool double_sided() const noexcept;
    [[nodiscard]] bool overrides_double_sided() const noexcept { return double_sided_.has_value(); }

    [[nodiscard]] std::string_view shader() const noexcept { return shader_; }
    [[nodiscard]] bool uses_feature(std::string_view feature) const noexcept;
    [[nodiscard]] const MaterialRef& parent() const noexcept { return parent_; }
    [[nodiscard]] const ShaderBlock* properties() const noexcept;
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

private:
    friend class MaterialLibrary;
    friend struct detail::MaterialAccess;
    friend class detail::MaterialRebinder;

    Material(std::string shader, std::shared_ptr<detail::ShaderVariants> variants, MaterialRef parent);
    void mark_dirty();
    void mark_state_dirty(std::uint64_t epoch);
    void advance_state_revision();
    void advance_own_state_revision();
    [[nodiscard]] Result<> select_variant();

    std::string shader_;
    std::shared_ptr<detail::ShaderVariants> variants_;
    std::shared_ptr<detail::ShaderProgram> program_;
    ShaderFeatureMask features_ = 0;
    MaterialRef parent_;
    std::vector<Material*> children_;
    std::unique_ptr<detail::MaterialValues> values_;
    const TextureLibrary* textures_ = nullptr;
    detail::MaterialBuffer* buffer_ = nullptr;
    std::uint32_t record_offset_ = 0;
    std::uint32_t buffer_index_ = 0;
    std::uint32_t dirty_index_ = std::numeric_limits<std::uint32_t>::max();
    std::uint64_t uploaded_revision_ = UINT64_MAX;
    std::optional<AlphaMode> alpha_mode_;
    std::optional<bool> double_sided_;
    std::uint64_t state_revision_ = 0;
    std::uint64_t revision_ = 0;
};

}
