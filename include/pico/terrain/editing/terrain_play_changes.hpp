#pragma once

#include <pico/terrain/editing/terrain_stroke.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/world/entity.hpp>

#include <functional>
#include <memory>
#include <vector>

namespace pico
{

class JobSystem;

class TerrainPlayChanges
{
public:
    explicit TerrainPlayChanges(JobSystem& jobs) noexcept : jobs_(jobs) {}

    bool make(const Entity& entity, const TerrainRef& terrain, const std::function<bool(TerrainStroke&)>& change);
    void restore_unused();
    void restore_all();

private:
    struct ChangedTerrain
    {
        Entity entity;
        std::weak_ptr<LoadedTerrain> terrain;
        TerrainStrokeMemory memory;
    };

    [[nodiscard]] ChangedTerrain& find_or_add(const TerrainRef& terrain);
    void restore(const ChangedTerrain& changed);

    JobSystem& jobs_;
    std::vector<ChangedTerrain> changed_;
};

}
