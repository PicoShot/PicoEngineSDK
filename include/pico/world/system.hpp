#pragma once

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
};

}
