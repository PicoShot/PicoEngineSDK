#pragma once

#include <pico/graphics/lod.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>
#include <pico/graphics/terrain/detail/terrain_region_change.hpp>
#include <pico/graphics/terrain/terrain_desc.hpp>

#include <span>
#include <vector>

namespace pico::detail
{

class TerrainCasterChanges
{
public:
    void begin_frame(const LodSettings& lod) noexcept;
    void add_replacement(const TerrainDesc& before, const TerrainDesc& after);
    void add_new_look(const TerrainDesc& terrain);
    void add_regions(const TerrainDesc& terrain, std::span<const TerrainRegionChange> regions);

    [[nodiscard]] std::span<const ShadowCasterChange> all() const noexcept { return changes_; }

private:
    std::vector<ShadowCasterChange> changes_;
    float error_in_texels_ = 0.0f;
};

}
