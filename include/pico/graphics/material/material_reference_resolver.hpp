#pragma once

#include <pico/assets/asset_reference.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/texture/texture.hpp>

#include <string>

namespace pico
{

class MaterialReferenceResolver
{
public:
    virtual ~MaterialReferenceResolver() = default;

    [[nodiscard]] virtual Result<std::string> resolve_shader(const AssetReference& shader) = 0;
    [[nodiscard]] virtual Result<TextureRef> resolve_texture(const AssetReference& texture) = 0;
    [[nodiscard]] virtual Result<MaterialRef> resolve_material(const AssetReference& material) = 0;
};

}
