#pragma once

#include <pico/world/scene_id.hpp>

#include <cstdint>

namespace pico
{

class World;

enum class SystemPhase : std::uint8_t
{
    FIXED_UPDATE,
    PHYSICS,
    AFTER_PHYSICS,
    UPDATE,
    LATE_UPDATE,
    PRE_RENDER,
};

inline constexpr std::uint32_t SYSTEM_PHASE_COUNT = 6;

class System
{
public:
    virtual ~System() = default;

    virtual void update(World& world, float delta_seconds) = 0;
    virtual void on_scene_entered(World& world, SceneId scene, SceneVisit visit)
    {
        (void)world;
        (void)scene;
        (void)visit;
    }
    virtual void on_scene_left(World& world, SceneId scene)
    {
        (void)world;
        (void)scene;
    }
};

}
