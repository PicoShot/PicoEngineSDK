#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/terrain/terrain_desc.hpp>

#include <cstddef>
#include <memory>

namespace pico
{

class Renderer;

namespace detail
{
class TerrainSystem;
}

class PICO_API SceneTerrains
{
public:
    ~SceneTerrains();

    SceneTerrains(const SceneTerrains&) = delete;
    SceneTerrains& operator=(const SceneTerrains&) = delete;

    void submit(const TerrainDesc& terrain);
    [[nodiscard]] std::size_t tiles_updated_last_frame() const noexcept;

private:
    friend class Renderer;

    explicit SceneTerrains(std::unique_ptr<detail::TerrainSystem> system) noexcept;

    std::unique_ptr<detail::TerrainSystem> system_;
};

}
