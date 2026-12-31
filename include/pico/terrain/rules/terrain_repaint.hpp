#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/terrain/paths/terrain_path_shaper.hpp>
#include <pico/terrain/rules/terrain_rules.hpp>

#include <chrono>
#include <cstddef>
#include <vector>

namespace pico
{

class JobSystem;

class TerrainRepaint
{
public:
    PICO_API explicit TerrainRepaint(TerrainRef terrain);

    PICO_API void restart();
    PICO_API void advance(JobSystem& jobs, std::chrono::microseconds budget);
    PICO_API void finish(JobSystem& jobs);

    [[nodiscard]] const TerrainRef& terrain() const noexcept { return terrain_; }
    [[nodiscard]] bool finished() const noexcept { return waiting_ == 0; }

private:
    void repaint_next(JobSystem& jobs);
    [[nodiscard]] TerrainTileRef repainted(const TerrainTileId& id) const;

    TerrainRef terrain_;
    TerrainRules rules_;
    TerrainPathShaper paths_;
    std::vector<TerrainSampleRect> parts_;
    std::size_t next_ = 0;
    std::size_t waiting_ = 0;
};

}
