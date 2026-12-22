#pragma once

#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/lod.hpp>

#include <array>
#include <cstdint>
#include <vector>

namespace pico
{

struct GpuPassTime
{
    const char* name = nullptr;
    float ms = 0.0f;
};

struct RenderStats
{
    static constexpr std::uint32_t GPU_TIME_WINDOW = 30;

    std::uint32_t visible_objects = 0;
    std::array<std::uint32_t, MAX_MESH_LODS> visible_by_lod{};
    std::uint32_t drawn_triangles = 0;
    std::uint32_t lod0_triangles = 0;
    bool auto_exposure_active = false;
    float adapted_exposure = 1.0f;
    float adapted_luminance = 0.18f;
    float adapted_ev100 = 0.5260688f;
    float target_ev100 = 0.5260688f;
    std::array<std::uint32_t, EXPOSURE_HISTOGRAM_BINS> luminance_histogram{};
    float gpu_frame_ms = 0.0f;
    std::vector<GpuPassTime> gpu_passes;
};

}
