#pragma once

#include <pico/core/api.hpp>

#include <cstdint>
#include <optional>
#include <string_view>

namespace pico::detail
{

struct GpuEngineInstance
{
    std::uint32_t process_id = 0;
    std::uint64_t luid = 0;
    std::uint32_t engine = 0;

    bool operator==(const GpuEngineInstance&) const = default;
};

[[nodiscard]] PICO_API std::optional<GpuEngineInstance> parse_gpu_engine_instance(std::wstring_view name) noexcept;
[[nodiscard]] PICO_API std::optional<std::uint64_t> parse_gpu_adapter_luid(std::wstring_view name) noexcept;

}
