#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

struct GpuAdapterInfo
{
    std::string name;
    std::uint64_t luid = 0;
    std::uint64_t memory_bytes = 0;
};

struct GpuMemoryBudget
{
    std::uint64_t process_used = 0;
    std::uint64_t process_budget = 0;
};

enum class GpuMemoryCategory : std::uint8_t
{
    TEXTURES,
    RENDER_TARGETS,
    MESHES,
    RENDER_GRAPH,
    EFFECTS,
    SCENE_DATA,
    TERRAIN,
    INTERFACE,
};

inline constexpr std::size_t GPU_MEMORY_CATEGORY_COUNT = 8;

struct GpuMemoryResource
{
    std::string name;
    GpuMemoryCategory category = GpuMemoryCategory::TEXTURES;
    std::uint64_t bytes = 0;
};

struct GpuMemoryReport
{
    std::optional<GpuMemoryBudget> budget;
    std::vector<GpuMemoryResource> resources;
};

}
