#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/editing/terrain_edit.hpp>
#include <pico/terrain/editing/terrain_grid.hpp>
#include <pico/terrain/editing/terrain_sparse_grid.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/terrain/paths/terrain_path_shaper.hpp>
#include <pico/terrain/rules/terrain_rules.hpp>

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace pico
{

using TerrainHeightEdit = std::function<float(const TerrainGrid<float>& before, const IVec2& sample)>;
using TerrainHeightRework = std::function<void(TerrainGrid<float>& heights)>;
using TerrainNewHeight = std::function<float(const IVec2& sample)>;
using TerrainGroundEdit = std::function<TerrainGround(const TerrainGround& before, const IVec2& sample)>;

using TerrainCoverAmount = std::function<float(const IVec2& sample)>;
using TerrainCoverBlend = std::function<TerrainGround(const TerrainGround& before, float coverage)>;
using TerrainPlantEdit = std::function<void(const UVec2& tile, std::vector<TerrainPlant>& plants)>;

struct TerrainStrokeMemory
{
    TerrainSparseGrid heights{std::numeric_limits<float>::quiet_NaN()};
    TerrainOriginals original;
};

class PICO_API TerrainStroke
{
public:
    TerrainStroke(TerrainRef terrain, JobSystem& jobs, TerrainChangeKind kind = TerrainChangeKind::PERMANENT);

    TerrainStroke(const TerrainStroke&) = delete;
    TerrainStroke& operator=(const TerrainStroke&) = delete;

    [[nodiscard]] const LoadedTerrain& terrain() const noexcept { return *terrain_; }
    [[nodiscard]] const TerrainShape& shape() const noexcept { return terrain_->shape(); }
    [[nodiscard]] bool load(const TerrainSampleRect& area) { return terrain_->load_samples_around(area); }

    bool change_heights(const TerrainSampleRect& area, std::int32_t margin, const TerrainHeightEdit& edit);
    bool rework_heights(const TerrainSampleRect& area, const TerrainHeightRework& rework);
    bool set_heights(const TerrainSampleRect& area, const TerrainNewHeight& height);
    bool change_ground(const TerrainSampleRect& area, const TerrainGroundEdit& edit);
    bool cover_ground(const TerrainSampleRect& area, const TerrainCoverAmount& amount, const TerrainCoverBlend& blend);
    bool uncover_ground(const TerrainSampleRect& area, const TerrainCoverAmount& amount);
    void change_plants(std::span<const UVec2> tiles, const TerrainPlantEdit& edit);

    bool change_paths(std::vector<TerrainPath> paths);

    void cancel();
    [[nodiscard]] TerrainEdit finish();

    void resume(TerrainStrokeMemory memory);
    [[nodiscard]] TerrainStrokeMemory pause();

private:
    [[nodiscard]] TerrainGrid<float> new_heights(const TerrainSampleRect& rect, const TerrainNewHeight& height) const;
    [[nodiscard]] TerrainGrid<float> read_heights(const TerrainSampleRect& rect) const;
    [[nodiscard]] TerrainGrid<float> add_coverage(const TerrainSampleRect& rect, const TerrainCoverAmount& amount);
    [[nodiscard]] bool renew_paths(const TerrainSampleRect& area);
    [[nodiscard]] TerrainTileRef original(const TerrainTileId& id) const;
    [[nodiscard]] TerrainTileRef editable(const TerrainTileRef& shown) const;
    template <class Blend>
    [[nodiscard]] bool change_cover(const TerrainSampleRect& area, const TerrainCoverAmount& amount,
                                    const Blend& blend);
    template <class Change>
    [[nodiscard]] std::vector<TerrainTileChange> changed_tiles(const TerrainSampleRect& rect,
                                                               const Change& change) const;
    template <class Change> [[nodiscard]] bool change_tiles(const TerrainSampleRect& rect, const Change& change);
    [[nodiscard]] TerrainPlantListRef edited_plants(const UVec2& tile, const TerrainPlantEdit& edit) const;
    void remember_unsaved();
    [[nodiscard]] bool commit(std::vector<TerrainTileChange> changes, const TerrainSampleRect& changed);
    void forget();

    TerrainRef terrain_;
    JobSystem& jobs_;
    TerrainChangeKind kind_;
    TerrainRules rules_;
    std::optional<TerrainPathShaper> paths_;
    std::optional<TerrainUnsavedChanges> unsaved_before_;
    std::optional<std::vector<TerrainPath>> paths_before_;
    TerrainSparseGrid coverage_{0.0f};
    TerrainStrokeMemory memory_;
    TerrainSampleRect changed_;
};

}
