#pragma once

namespace pico
{

struct InputSettings
{
    float press_point = 0.5f;
    float release_threshold = 0.75f;
    float stick_deadzone_min = 0.125f;
    float stick_deadzone_max = 0.925f;
};

}
