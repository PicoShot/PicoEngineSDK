#pragma once

#include <pico/terrain/editing/terrain_grid.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

namespace pico
{

class TerrainSparseGrid
{
public:
    explicit TerrainSparseGrid(float empty) noexcept : empty_(empty) {}

    [[nodiscard]] TerrainGrid<float> read(const TerrainSampleRect& rect) const;
    void write(const TerrainGrid<float>& values);
    void clear() noexcept { chunks_.clear(); }

private:
    using ChunkId = std::pair<std::int32_t, std::int32_t>;
    using Chunk = std::vector<float>;

    float empty_ = 0.0f;
    std::map<ChunkId, Chunk> chunks_;
};

}
