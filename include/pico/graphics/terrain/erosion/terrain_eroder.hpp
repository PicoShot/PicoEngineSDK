#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/terrain/generation/terrain_erosion.hpp>

#include <memory>
#include <optional>
#include <vector>

namespace pico
{

class Renderer;

namespace detail
{
class TerrainErosionSystem;
}

struct TerrainErosionWork
{
    UVec2 size{0};
    float cell_size = 1.0f;
    std::vector<float> heights;
    TerrainErosion settings;
};

class PICO_API TerrainEroder
{
public:
    ~TerrainEroder();

    TerrainEroder(const TerrainEroder&) = delete;
    TerrainEroder& operator=(const TerrainEroder&) = delete;

    void start(TerrainErosionWork work);
    void cancel();
    [[nodiscard]] bool is_busy() const noexcept;
    [[nodiscard]] std::optional<std::vector<float>> take_height_changes();

private:
    friend class Renderer;

    explicit TerrainEroder(std::unique_ptr<detail::TerrainErosionSystem> system) noexcept;

    std::unique_ptr<detail::TerrainErosionSystem> system_;
};

}
