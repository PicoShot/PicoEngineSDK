#pragma once

#include <pico/game/spawner.hpp>
#include <pico/world/system.hpp>

namespace pico::detail
{

class SpawnerSystem final : public System
{
public:
    explicit SpawnerSystem(Spawner& spawner) noexcept : spawner_(spawner) {}

    void update(World&, float) override { spawner_.add_loaded_models(); }
    void on_scene_left(World&, SceneId) override { spawner_.forget_loaded(); }

private:
    Spawner& spawner_;
};

}
