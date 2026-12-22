#pragma once

#include <pico/graphics/material/material.hpp>
#include <pico/graphics/material/material_document.hpp>

#include <string_view>

namespace pico
{

class MaterialPropertyTarget
{
public:
    virtual ~MaterialPropertyTarget() = default;

    [[nodiscard]] virtual const Material& material() const = 0;
    [[nodiscard]] virtual bool overrides(std::string_view property) const = 0;
    [[nodiscard]] virtual bool overrides_alpha_mode() const = 0;
    [[nodiscard]] virtual bool overrides_double_sided() const = 0;
    [[nodiscard]] virtual bool inherits_from_parent() const = 0;

    virtual void set_uniform(const MaterialUniformOverride& value) = 0;
    virtual void set_sampler(std::string_view name, SamplerType sampler) = 0;
    virtual void set_alpha_mode(AlphaMode mode) = 0;
    virtual void set_double_sided(bool double_sided) = 0;
    virtual void reset(std::string_view property) = 0;
    virtual void reset_alpha_mode() = 0;
    virtual void reset_double_sided() = 0;

    virtual void draw_texture(const ShaderResource& texture, const char* label) = 0;
    virtual void end_edit() = 0;
};

}
