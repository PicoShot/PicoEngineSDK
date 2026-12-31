#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/scene/render_scene.hpp>
#include <pico/graphics/terrain/terrain_desc.hpp>

#include <cstdint>
#include <optional>

namespace pico::detail
{

class TerrainObject
{
public:
    [[nodiscard]] Result<> show(RenderScene& scene, const TerrainDesc& terrain, const MaterialRef& default_material);
    void hide(RenderScene& scene);

    [[nodiscard]] std::uint32_t slot() const noexcept { return id_ ? id_->index : 0u; }

private:
    void move(RenderScene& scene, const RenderTerrainDesc& desc) const;

    std::optional<RenderObjectId> id_;
    RenderTerrainDesc shown_;
};

}
