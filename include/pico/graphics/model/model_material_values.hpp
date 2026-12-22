#pragma once

#include <pico/graphics/model/model_asset.hpp>

#include <string_view>

namespace pico
{

[[nodiscard]] constexpr std::string_view model_material_shader(const ModelMaterialAsset& material) noexcept
{
    return material.shader == ModelShaderType::UNLIT ? "engine://shaders/materials/unlit.pshader"
                                                     : "engine://shaders/materials/pbr.pshader";
}

void visit_model_material_values(const ModelMaterialAsset& material, auto&& target)
{
    target.alpha_mode(material.alpha_mode);
    target.double_sided(material.double_sided);
    target.uniform("base_color", material.base_color);
    target.uniform("uv_scale", material.uv_scale);
    target.uniform("alpha_cutoff", material.alpha_cutoff);
    target.sampler("surface_sampler", material.sampler);
    target.texture("base_color_map", material.base_color_texture);
    if (material.shader == ModelShaderType::UNLIT)
    {
        return;
    }
    target.uniform("metallic", material.metallic);
    target.uniform("roughness", material.roughness);
    target.uniform("normal_scale", material.normal_scale);
    target.uniform("occlusion_strength", material.occlusion_strength);
    target.uniform("emissive", material.emissive);
    target.texture("metallic_roughness_map", material.metallic_roughness_texture);
    target.texture("normal_map", material.normal_texture);
    target.texture("occlusion_map", material.occlusion_texture);
    target.texture("emissive_map", material.emissive_texture);
}

}
