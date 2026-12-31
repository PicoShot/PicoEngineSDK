#pragma once

#include <pico/core/api.hpp>
#include <pico/inspectors/material_property_target.hpp>

namespace pico
{

class PICO_API RuntimeMaterialPropertyTarget final : public MaterialPropertyTarget
{
public:
    explicit RuntimeMaterialPropertyTarget(Material& material) noexcept : material_(material) {}

    [[nodiscard]] const Material& material() const override { return material_; }
    [[nodiscard]] bool overrides(std::string_view property) const override
    {
        return material_.overrides(hash_id(property));
    }
    [[nodiscard]] bool overrides_alpha_mode() const override { return material_.overrides_alpha_mode(); }
    [[nodiscard]] bool overrides_double_sided() const override { return material_.overrides_double_sided(); }
    [[nodiscard]] bool inherits_from_parent() const override { return material_.parent() != nullptr; }

    void set_uniform(const MaterialUniformOverride& value) override;
    void set_sampler(std::string_view name, SamplerType sampler) override
    {
        material_.set_sampler(hash_id(name), sampler);
    }
    void set_alpha_mode(AlphaMode mode) override { material_.set_alpha_mode(mode); }
    void set_double_sided(bool double_sided) override { material_.set_double_sided(double_sided); }
    void reset(std::string_view property) override { material_.reset(hash_id(property)); }
    void reset_alpha_mode() override { material_.reset_alpha_mode(); }
    void reset_double_sided() override { material_.reset_double_sided(); }

    void draw_texture(const ShaderResource& texture, const char* label) override;
    void end_edit() override {}

private:
    Material& material_;
};

}
