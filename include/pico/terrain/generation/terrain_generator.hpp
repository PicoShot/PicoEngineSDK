#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/editing/terrain_stroke.hpp>
#include <pico/terrain/generation/terrain_generation.hpp>
#include <pico/terrain/generation/terrain_height_changes.hpp>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace pico
{

class TerrainEroder;

class PICO_API TerrainGenerator
{
public:
    TerrainGenerator(TerrainRef terrain, TerrainEroder& eroder, JobSystem& jobs);
    ~TerrainGenerator();

    TerrainGenerator(const TerrainGenerator&) = delete;
    TerrainGenerator& operator=(const TerrainGenerator&) = delete;

    void show(const TerrainGeneration& settings);
    void update(std::chrono::microseconds budget);
    [[nodiscard]] bool is_busy() const noexcept { return requested_ || eroding_ || waiting_parts_ > 0; }

    void cancel();
    [[nodiscard]] TerrainEdit finish();

private:
    void start_requested();
    void show_result(const TerrainGeneration& settings, TerrainHeightChanges changes);
    void apply_next_part();
    void keep_original(const TerrainSampleRect& part);
    [[nodiscard]] float ground_height(const TerrainGeneration& settings, const IVec2& sample) const;
    [[nodiscard]] std::uint32_t samples_per_cell(const TerrainErosion& erosion) const noexcept;

    TerrainRef terrain_;
    TerrainEroder& eroder_;
    JobSystem& jobs_;
    TerrainTiles original_;
    TerrainStroke stroke_;
    std::vector<TerrainSampleRect> parts_;
    std::size_t next_part_ = 0;
    std::size_t waiting_parts_ = 0;
    std::optional<TerrainGeneration> requested_;
    std::optional<TerrainGeneration> eroding_;
    std::optional<TerrainGeneration> shown_;
    TerrainHeightChanges changes_;
};

}
