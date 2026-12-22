#pragma once

#include <pico/core/api.hpp>
#include <pico/profiling/frame_record.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace pico::profiler
{

inline constexpr std::size_t DEFAULT_HISTORY_CAPACITY = 300;

PICO_API void end_frame();

[[nodiscard]] PICO_API std::optional<std::uint64_t> recording_frame_index();
PICO_API void attach_gpu_zones(std::uint64_t frame_index, std::span<const GpuZoneRecord> zones);

PICO_API void set_thread_name(std::string_view name);
[[nodiscard]] PICO_API std::string thread_name(std::uint32_t thread);

PICO_API void set_recording(bool recording) noexcept;
[[nodiscard]] PICO_API bool is_recording() noexcept;

PICO_API void set_history_capacity(std::size_t frames);
[[nodiscard]] PICO_API std::size_t history_capacity();

[[nodiscard]] PICO_API std::size_t frame_count();
[[nodiscard]] PICO_API const FrameRecord& frame(std::size_t index);
[[nodiscard]] PICO_API const FrameRecord* latest_frame();
[[nodiscard]] PICO_API const FrameRecord* latest_gpu_frame();

}
