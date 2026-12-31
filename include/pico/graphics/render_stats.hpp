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

struct PassDraws
{
    const char* name = nullptr;
    std::uint32_t cpu_requests = 0;
    std::uint32_t gpu_draws = 0;
};

struct GpuPassWork
{
    const char* name = nullptr;
    std::uint64_t vertices = 0;
    std::uint64_t triangles = 0;
    std::uint64_t visible_triangles = 0;
    std::uint64_t pixels = 0;
    std::uint64_t compute_threads = 0;
};

struct DrawStats
{
    std::uint32_t cpu_requests = 0;
    std::uint32_t gpu_draws = 0;
    std::uint32_t interface_draws = 0;
};

struct RenderStats
{
    static constexpr std::uint32_t GPU_TIME_WINDOW = 30;

    std::uint32_t visible_objects = 0;
    std::array<std::uint32_t, MAX_MESH_LODS> visible_by_lod{};
    std::uint32_t drawn_triangles = 0;
    std::uint32_t lod0_triangles = 0;
    DrawStats draws;
    std::vector<PassDraws> pass_draws;
    bool auto_exposure_active = false;
    float adapted_exposure = 1.0f;
    float adapted_luminance = 0.18f;
    float adapted_ev100 = 0.5260688f;
    float target_ev100 = 0.5260688f;
    std::array<std::uint32_t, EXPOSURE_HISTOGRAM_BINS> luminance_histogram{};
    float gpu_frame_ms = 0.0f;
    std::vector<GpuPassTime> gpu_passes;
    std::vector<GpuPassWork> pass_work;
};

}
