#pragma once

#include <pico/core/api.hpp>

namespace pico
{

class GameRuntime;
class Time;
class World;

class PICO_API GameTime
{
public:
    GameTime(World& world, Time& time) noexcept : world_(&world), time_(&time) {}

    [[nodiscard]] double elapsed() const noexcept;
    [[nodiscard]] float unscaled_delta() const noexcept;

    [[nodiscard]] float time_scale() const noexcept;
    void set_time_scale(float scale) const noexcept;

private:
    friend class GameRuntime;
    void restart() const noexcept;

    World* world_;
    Time* time_;
};

}
