#pragma once

#include <pico/core/api.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace pico
{

struct ProcessorInfo
{
    std::string name;
    std::uint32_t logical_processors = 0;
};

struct UtilizationPercent
{
    float system = 0.0f;
    float process = 0.0f;
};

struct SystemMemoryUsage
{
    std::uint64_t total = 0;
    std::uint64_t system_used = 0;
    std::uint64_t process_used = 0;
};

struct SystemUsage
{
    std::uint64_t sample_index = 0;
    std::optional<UtilizationPercent> processor;
    std::optional<UtilizationPercent> gpu;
    std::optional<SystemMemoryUsage> memory;
    std::optional<std::uint64_t> video_memory_used;
};

[[nodiscard]] PICO_API ProcessorInfo query_processor_info();

}
