#pragma once

namespace pico::detail
{

struct ReverbSettings
{
    float level = 0.0f;
    float decay_seconds = 1.5f;
    float pre_delay_ms = 20.0f;
    float damping = 0.5f;
};

}
