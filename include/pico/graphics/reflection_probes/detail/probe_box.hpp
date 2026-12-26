#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/reflection_probes/reflection_probe.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

[[nodiscard]] PICO_API Vec4 probe_box_sphere(const ReflectionProbeDesc& probe) noexcept;
[[nodiscard]] PICO_API float probe_box_volume(const ReflectionProbeDesc& probe) noexcept;
[[nodiscard]] PICO_API bool is_seen_by_probe(const ReflectionProbeDesc& probe, const Vec4& sphere) noexcept;
[[nodiscard]] PICO_API GpuReflectionProbe gpu_probe_box(const ReflectionProbeDesc& probe) noexcept;

}
