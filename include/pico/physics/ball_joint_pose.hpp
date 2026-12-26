#pragma once

#include <pico/math/types.hpp>

namespace pico
{

struct BallJointPose
{
    Vec3 rest_axis{0.0f, 1.0f, 0.0f};
    float swing = 0.0f;
    float twist = 0.0f;
};

}
