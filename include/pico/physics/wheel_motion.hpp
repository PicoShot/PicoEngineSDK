#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <optional>

namespace pico
{

struct WheelControls
{
    float drive_torque = 0.0f;
    float brake_torque = 0.0f;
    float steering = 0.0f;

    bool operator==(const WheelControls&) const = default;
};

struct WheelGround
{
    Entity body;
    Entity collider;
    Vec3 point{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
};

struct WheelMotion
{
    std::optional<WheelGround> ground;
    WheelControls controls;
    float spin_speed = 0.0f;
    float compression = 0.0f;
    float load = 0.0f;
    float forward_slip = 0.0f;
    float sideways_slip = 0.0f;
    bool slipping = false;
};

}
