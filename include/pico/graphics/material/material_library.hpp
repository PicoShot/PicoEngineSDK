#pragma once

#include <pico/core/api.hpp>
#include <pico/core/hash.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>

#include <memory>
#include <string_view>

namespace pico
{

class Renderer;
class TextureLibrary;
struct ShaderAsset;

inline constexpr std::string_view DEFAULT_MATERIAL_SHADER = "engine://shaders/materials/pbr.pshader";

namespace detail
{
class MaterialBuffer;
class ProgramLibrary;
class ShaderVariants;
}

class PICO_API MaterialLibrary
{
public:
    [[nodiscard]] Result<MaterialRef> create(std::string_view shader);
    [[nodiscard]] Result<MaterialRef> create(StringId shader);
    [[nodiscard]] Result<MaterialRef> create(std::string_view name, ShaderAsset shader);
    [[nodiscard]] Result<MaterialRef> create_child(const MaterialRef& parent);
    [[nodiscard]] Result<MaterialRef> create_default();
    [[nodiscard]] Result<MaterialRef> default_material();

    [[nodiscard]] Result<> set_shader(Material& material, std::string_view shader);
    [[nodiscard]] Result<> set_parent(Material& material, const MaterialRef& parent);
    [[nodiscard]] Result<> clear_parent(Material& material);
    [[nodiscard]] Result<> adopt_reloaded_shader(detail::ShaderVariants& previous,
                                                 const std::shared_ptr<detail::ShaderVariants>& replacement);

private:
    friend class Renderer;
    MaterialLibrary(detail::ProgramLibrary& programs, TextureLibrary& textures,
                    detail::MaterialBuffer& records) noexcept
        : programs_(programs), textures_(textures), records_(records)
    {
    }

    [[nodiscard]] Result<MaterialRef> make(std::string_view shader, std::shared_ptr<detail::ShaderVariants> variants,
                                           MaterialRef parent);

    detail::ProgramLibrary& programs_;
    TextureLibrary& textures_;
    detail::MaterialBuffer& records_;
    MaterialRef default_base_;
};

}
