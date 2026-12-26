#pragma once

#include <pico/math/coordinate_system.hpp>
#include <pico/math/types.hpp>

#include <glm/gtc/quaternion.hpp>

namespace pico
{

struct Pose
{
    Vec3 position{0.0f};
    Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};

    [[nodiscard]] Vec3 forward() const noexcept { return rotation * WORLD_FORWARD; }
    [[nodiscard]] Vec3 right() const noexcept { return rotation * WORLD_RIGHT; }
    [[nodiscard]] Vec3 up() const noexcept { return rotation * WORLD_UP; }
};

}
