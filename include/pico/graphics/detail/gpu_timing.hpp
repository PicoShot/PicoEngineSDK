#pragma once

namespace pico::detail
{

inline constexpr const char* GPU_FRAME_TIMING = "GPU Frame";

struct GpuTiming
{
    const char* name = nullptr;
    float ms = 0.0f;
};

}
