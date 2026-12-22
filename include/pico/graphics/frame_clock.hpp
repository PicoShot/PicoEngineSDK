#pragma once

namespace pico
{
struct FrameClock
{
    double elapsed_seconds = 0.0;
    float delta_seconds = 0.0f;
};
}
